#include "Jobs/JobSystem.hpp"
#include "Jobs/JobHandle.hpp"
#include "Jobs/AccessTracker.hpp" // Добавляем
#include <iostream>
#include <vector>

// Задание для iJobParallelFor
class MyParallelForJob : public Jobs::iJobParallelFor {
public:
    std::vector<int> data;
    MyParallelForJob(size_t size) : data(size) {}

    void Execute(int p_index) override {
        data[p_index] = p_index * 2;
    }

    std::vector<Jobs::JobHandle> GetDependencies() override {
        return {};
    }

    std::vector<Jobs::AccessInfo> GetAccessInfo() override {
        // Здесь ты будешь возвращать информацию о доступе к ресурсам.
        // Пока просто пустой вектор, так как у нас нет NativeArray.
        return {};
    }
};

// Аналогично, нужно обновить и MyJob
class MyJob : public Jobs::iJob {
public:
    int result = 0;

    void Execute() override {
        for (int i = 0; i < 100000; ++i) {
            result += i;
        }
    }

    std::vector<Jobs::JobHandle> GetDependencies() override {
        return {};
    }

    std::vector<Jobs::AccessInfo> GetAccessInfo() override {
        // Возвращаем пустой вектор, так как нет доступа к общим данным.
        return {};
    }
};

int main() {
    // 1. Использование iJob
    std::cout << "Starting basic job..." << std::endl;
    auto job = std::make_unique<MyJob>();
    Jobs::JobHandle handle = Jobs::JobSystem::GetInstance().Schedule(std::move(job));
    handle.Complete();
    std::cout << "Basic job completed." << std::endl;

    // 2. Использование iJobParallelFor
    std::cout << "\nStarting ParallelFor job..." << std::endl;
    const int iterations = 1000;
    auto parallelJob = std::make_unique<MyParallelForJob>(iterations);
    Jobs::JobHandle parallelHandle = Jobs::JobSystem::GetInstance().Schedule(std::move(parallelJob), iterations);
    parallelHandle.Complete();
    std::cout << "ParallelFor job completed." << std::endl;

    // 3. Создание цепочки зависимостей
    std::cout << "\nStarting dependency chain..." << std::endl;
    auto firstJob = std::make_unique<MyJob>();
    Jobs::JobHandle firstHandle = Jobs::JobSystem::GetInstance().Schedule(std::move(firstJob));

    auto secondJob = std::make_unique<MyJob>();
    Jobs::JobHandle secondHandle = Jobs::JobSystem::GetInstance().Schedule(std::move(secondJob), firstHandle);

    secondHandle.Complete();
    std::cout << "Dependency chain completed." << std::endl;

    return 0;
}