#include "Jobs/JobSystem.hpp"
#include "Jobs/api/iJob.hpp"
#include "Jobs/api/iJobParallelFor.hpp"
#include "Jobs/JobHandle.hpp"
#include "Jobs/AccessTracker.hpp"
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <unordered_map>
#include <iostream>
#include <future>

namespace Jobs {

    struct JobInfo {
        uint64_t _jobId;
        std::unique_ptr<iJob> _job;
        JobHandle _dependency;
        std::shared_ptr<std::atomic<bool>> _isCompleted;
    };

    class JobSystem::Impl {
    public:
        Impl();
        ~Impl();

        JobHandle Schedule(std::unique_ptr<iJob> p_job, const JobHandle& p_dependsOn);
        JobHandle Schedule(std::unique_ptr<iJobParallelFor> p_job, int p_iterations, const JobHandle& p_dependsOn);
        void Complete(const JobHandle& p_jobHandle);
        void CompleteAllJobs();

    private:
        void _workerThreadLoop();

        std::vector<std::thread> _workerThreads;
        std::queue<JobInfo> _jobQueue;
        std::mutex _queueMutex;
        std::condition_variable _queueCondition;
        std::atomic<bool> _isStopping;
        uint64_t _nextJobId = 1;
        std::unordered_map<uint64_t, std::shared_ptr<std::atomic<bool>>> _jobStatus;
    };

    JobSystem::Impl::Impl() : _isStopping(false) {
        const unsigned int numThreads = std::thread::hardware_concurrency();
        for (unsigned int i = 0; i < numThreads; ++i) {
            _workerThreads.emplace_back(&Impl::_workerThreadLoop, this);
        }
    }

    JobSystem::Impl::~Impl() {
        _isStopping = true;
        _queueCondition.notify_all();
        for (auto& thread : _workerThreads) {
            if (thread.joinable()) {
                thread.join();
            }
        }
    }

    JobHandle JobSystem::Impl::Schedule(std::unique_ptr<iJob> p_job, const JobHandle& p_dependsOn) {
        std::vector<JobHandle> jobDependencies = p_job->GetDependencies();

        std::vector<AccessInfo> accessInfos = p_job->GetAccessInfo();
        std::vector<JobHandle> accessDependencies;
        for (const auto& accessInfo : accessInfos) {
            accessDependencies.push_back(AccessTracker::GetInstance().GetAccess(accessInfo.resourceId, accessInfo.accessType));
        }

        std::vector<JobHandle> allDependencies;
        allDependencies.push_back(p_dependsOn);
        allDependencies.insert(allDependencies.end(), jobDependencies.begin(), jobDependencies.end());
        allDependencies.insert(allDependencies.end(), accessDependencies.begin(), accessDependencies.end());

        uint64_t newJobId = _nextJobId++;
        JobInfo info;
        info._jobId = newJobId;
        info._job = std::move(p_job);
        info._dependency = JobHandle::CombineDependencies(allDependencies);
        info._isCompleted = std::make_shared<std::atomic<bool>>(false);

        AccessTracker::GetInstance().RegisterJob(info._jobId, accessInfos);

        {
            std::lock_guard<std::mutex> lock(_queueMutex);
            _jobStatus[newJobId] = info._isCompleted; // ✅ Исправлено: Сначала сохраняем shared_ptr
            _jobQueue.push(std::move(info));
        }
        _queueCondition.notify_one();

        JobHandle handle;
        handle._jobId = newJobId;
        return handle;
    }

    JobHandle JobSystem::Impl::Schedule(std::unique_ptr<iJobParallelFor> p_job, int p_iterations, const JobHandle& p_dependsOn) {
        JobHandle lastHandle = p_dependsOn;
        auto jobSharedPtr = std::shared_ptr<iJobParallelFor>(std::move(p_job));

        for (int i = 0; i < p_iterations; ++i) {
            class ParallelForJobWrapper : public iJob {
            private:
                std::shared_ptr<iJobParallelFor> _job;
                int _index;
            public:
                ParallelForJobWrapper(std::shared_ptr<iJobParallelFor> p_job, int p_index)
                    : _job(p_job), _index(p_index) {}
                void Execute() override {
                    _job->Execute(_index);
                }
                std::vector<JobHandle> GetDependencies() override {
                    return _job->GetDependencies();
                }
                std::vector<AccessInfo> GetAccessInfo() override {
                    return _job->GetAccessInfo();
                }
            };
            auto wrapper = std::make_unique<ParallelForJobWrapper>(jobSharedPtr, i);
            lastHandle = Schedule(std::move(wrapper), lastHandle);
        }
        return lastHandle;
    }

    void JobSystem::Impl::Complete(const JobHandle& p_jobHandle) {
        if (p_jobHandle._jobId == 0) {
            return;
        }

        std::shared_ptr<std::atomic<bool>> status;
        {
            std::lock_guard<std::mutex> lock(_queueMutex);
            auto it = _jobStatus.find(p_jobHandle._jobId);
            if (it != _jobStatus.end()) {
                status = it->second;
            } else {
                return;
            }
        }

        while (!status->load(std::memory_order_acquire)) {
            std::this_thread::yield();
        }
    }

    void JobSystem::Impl::CompleteAllJobs() {
        std::vector<uint64_t> jobIdsToComplete;
        {
            std::lock_guard<std::mutex> lock(_queueMutex);
            for (const auto& pair : _jobStatus) {
                jobIdsToComplete.push_back(pair.first);
            }
        }
        for (const auto& jobId : jobIdsToComplete) {
            Complete(JobHandle(jobId));
        }
    }

    void JobSystem::Impl::_workerThreadLoop() {
        while (!_isStopping) {
            JobInfo jobInfo;
            {
                std::unique_lock<std::mutex> lock(_queueMutex);
                _queueCondition.wait(lock, [this] {
                    return !_jobQueue.empty() || _isStopping;
                });

                if (_isStopping) {
                    return;
                }
                jobInfo = std::move(_jobQueue.front());
                _jobQueue.pop();
            }

            if (jobInfo._dependency._jobId != 0) {
                Complete(jobInfo._dependency);
            }

            jobInfo._job->Execute();

            if (jobInfo._isCompleted) {
                jobInfo._isCompleted->store(true, std::memory_order_release);
            }

            AccessTracker::GetInstance().ReleaseJob(jobInfo._jobId);

            std::lock_guard<std::mutex> lock(_queueMutex);
            _jobStatus.erase(jobInfo._jobId);
        }
    }

    JobSystem& JobSystem::GetInstance() {
        static JobSystem instance;
        return instance;
    }

    JobSystem::JobSystem() : _pimpl(std::make_unique<Impl>()) {}
    JobSystem::~JobSystem() = default;

    JobHandle JobSystem::Schedule(std::unique_ptr<iJob> p_job, const JobHandle& p_dependsOn) {
        return _pimpl->Schedule(std::move(p_job), p_dependsOn);
    }

    JobHandle JobSystem::Schedule(std::unique_ptr<iJobParallelFor> p_job, int p_iterations, const JobHandle& p_dependsOn) {
        return _pimpl->Schedule(std::move(p_job), p_iterations, p_dependsOn);
    }

    void JobSystem::Complete(const JobHandle& p_jobHandle) {
        _pimpl->Complete(p_jobHandle);
    }

    void JobSystem::Complete(const std::vector<JobHandle>& p_jobHandles) {
        for (const auto& handle : p_jobHandles) {
            JobSystem::GetInstance().Complete(handle);
        }
    }

    void JobSystem::CompleteAllJobs() {
        _pimpl->CompleteAllJobs();
    }

    void JobHandle::Complete() const {
        JobSystem::GetInstance().Complete(*this);
    }

    JobHandle JobHandle::CombineDependencies(const std::vector<JobHandle>& p_dependencies) {
        if (p_dependencies.empty()) {
            return {};
        }

        std::vector<uint64_t> jobIds;
        for (const auto& dep : p_dependencies) {
            if (dep._jobId != 0) {
                jobIds.push_back(dep._jobId);
            }
        }

        if (jobIds.empty()) {
            return {};
        }

        return JobHandle(jobIds.back());
    }
}