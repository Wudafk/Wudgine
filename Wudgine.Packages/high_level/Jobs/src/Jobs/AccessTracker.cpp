#include "Jobs/AccessTracker.hpp"
#include <iostream>

namespace Jobs {

    AccessTracker& AccessTracker::GetInstance() {
        static AccessTracker instance;
        return instance;
    }

    JobHandle AccessTracker::GetAccess(uint64_t p_resourceId, AccessType p_accessType) {
        std::lock_guard<std::mutex> lock(_accessMutex);

        std::vector<JobHandle> dependencies;
        auto it = _accessMap.find(p_resourceId);

        if (it != _accessMap.end()) {
            // Если есть писатель, добавляем его в зависимости
            if (it->second.writerJob._jobId != 0) {
                dependencies.push_back(it->second.writerJob);
            }

            // Если запрошен доступ на запись, все читатели тоже становятся зависимостями
            if (p_accessType == AccessType::ReadWrite) {
                for (const auto& jobId : it->second.readerJobs) {
                    dependencies.push_back(JobHandle(jobId));
                }
            }
        } else {
            // Ресурс не отслеживается, создаем новую запись
            _accessMap[p_resourceId] = {};
        }

        return JobHandle::CombineDependencies(dependencies);
    }

    void AccessTracker::RegisterJob(uint64_t p_jobId, const std::vector<AccessInfo>& p_accessInfo) {
        std::lock_guard<std::mutex> lock(_accessMutex);

        // Храним информацию о ресурсах, используемых заданием
        _jobResourceMap[p_jobId] = p_accessInfo;

        for (const auto& info : p_accessInfo) {
            if (info.accessType == AccessType::ReadWrite) {
                _accessMap[info.resourceId].writerJob = JobHandle(p_jobId);
                _accessMap[info.resourceId].readerJobs.clear();
            } else {
                _accessMap[info.resourceId].readerJobs.insert(p_jobId);
            }
        }
    }

    void AccessTracker::ReleaseJob(uint64_t p_jobId) {
        std::lock_guard<std::mutex> lock(_accessMutex);

        auto jobIt = _jobResourceMap.find(p_jobId);
        if (jobIt == _jobResourceMap.end()) {
            return;
        }

        // Освобождаем ресурсы, используемые заданием
        for (const auto& info : jobIt->second) {
            auto resourceIt = _accessMap.find(info.resourceId);
            if (resourceIt != _accessMap.end()) {
                if (info.accessType == AccessType::ReadWrite) {
                    if (resourceIt->second.writerJob._jobId == p_jobId) {
                        resourceIt->second.writerJob = JobHandle();
                    }
                } else {
                    resourceIt->second.readerJobs.erase(p_jobId);
                }
            }
        }
        _jobResourceMap.erase(p_jobId);
    }
}