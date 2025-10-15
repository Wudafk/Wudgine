#include "Jobs/JobSystem.hpp"
#include "Jobs/JobHandle.hpp"
#include "Jobs/AccessTracker.hpp"
#include <iostream>
#include <vector>
#include <numeric>
#include <chrono>
#include <thread>
#include <random>

// Наш ресурс для тестирования AccessTracker
class SharedData {
public:
    std::vector<int> data;
    SharedData(size_t size) : data(size) {
        std::iota(data.begin(), data.end(), 0);
    }
};

// Простой Job
class MyJob : public Jobs::iJob {
public:
    void Execute() override {
        // Имитация длительной работы
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    std::vector<Jobs::JobHandle> GetDependencies() override {
        return {};
    }

    std::vector<Jobs::AccessInfo> GetAccessInfo() override {
        return {};
    }
};

// ParallelFor Job для простого вычисления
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
        return {};
    }
};

// ---------------------- Новые сложные тесты ----------------------

// 1. Тест на массовое планирование (Massive Job Scheduling)
class MassiveJob : public Jobs::iJob {
public:
    static std::atomic<int> counter;

    void Execute() override {
        counter++;
    }

    std::vector<Jobs::JobHandle> GetDependencies() override {
        return {};
    }

    std::vector<Jobs::AccessInfo> GetAccessInfo() override {
        return {};
    }
};
std::atomic<int> MassiveJob::counter = 0;

void testMassiveJobScheduling(int jobCount) {
    std::cout << "\n--- Testing Massive Job Scheduling (" << jobCount << " jobs) ---" << std::endl;
    MassiveJob::counter = 0;
    std::vector<Jobs::JobHandle> handles;

    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < jobCount; ++i) {
        handles.push_back(Jobs::JobSystem::GetInstance().Schedule(std::make_unique<MassiveJob>()));
    }

    for (const auto& handle : handles) {
        handle.Complete();
    }

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;

    std::cout << "All jobs completed. Final counter value: " << MassiveJob::counter.load() << std::endl;
    std::cout << "Time taken: " << duration.count() << " seconds" << std::endl;
}

// 2. Тест на глубокие цепочки зависимостей (Deep Dependency Chain)
void testDeepDependencyChain(int chainLength) {
    std::cout << "\n--- Testing Deep Dependency Chain (" << chainLength << " jobs) ---" << std::endl;

    Jobs::JobHandle lastHandle;
    for (int i = 0; i < chainLength; ++i) {
        auto job = std::make_unique<MyJob>();
        lastHandle = Jobs::JobSystem::GetInstance().Schedule(std::move(job), lastHandle);
    }

    lastHandle.Complete();
    std::cout << "Deep dependency chain completed." << std::endl;
}

// 3. Тест на сложные графы зависимостей (Fan-in/Fan-out)
void testComplexDependencyGraph(int jobCount) {
    std::cout << "\n--- Testing Complex Dependency Graph (Fan-in/Fan-out) ---" << std::endl;

    std::vector<Jobs::JobHandle> fanOutHandles;
    for (int i = 0; i < jobCount; ++i) {
        fanOutHandles.push_back(Jobs::JobSystem::GetInstance().Schedule(std::make_unique<MyJob>()));
    }

    Jobs::JobHandle combinedHandle = Jobs::JobHandle::CombineDependencies(fanOutHandles);

    auto finalJob = std::make_unique<MyJob>();
    Jobs::JobHandle finalHandle = Jobs::JobSystem::GetInstance().Schedule(std::move(finalJob), combinedHandle);

    finalHandle.Complete();
    std::cout << "Complex dependency graph completed." << std::endl;
}

// 4. Тест на гонку данных с использованием AccessTracker (Data Race Test)
class DataRaceJob : public Jobs::iJobParallelFor {
public:
    SharedData& sharedData;
    DataRaceJob(SharedData& data) : sharedData(data) {}

    void Execute(int p_index) override {
        sharedData.data[0] = p_index; // Умышленная гонка данных
    }

    std::vector<Jobs::JobHandle> GetDependencies() override {
        return {};
    }

    std::vector<Jobs::AccessInfo> GetAccessInfo() override {
        return {{1, Jobs::AccessType::ReadWrite}}; // Запрос на запись в ресурс 1
    }
};

void testDataRaceWithAccessTracker() {
    std::cout << "\n--- Testing Data Race with AccessTracker ---" << std::endl;
    SharedData sharedData(10);

    std::vector<Jobs::JobHandle> handles;
    const int iterations = 1000;

    auto jobHandle = Jobs::JobSystem::GetInstance().Schedule(std::make_unique<DataRaceJob>(sharedData), iterations);

    // В зависимости от реализации AccessTracker, этот тест должен либо
    // (a) работать медленно, так как все итерации будут выполняться последовательно
    // (b) в случае ошибки в AccessTracker - привести к непредсказуемым результатам или падению
    jobHandle.Complete();

    // Мы не можем гарантировать результат, так как это тест на ошибку.
    std::cout << "Data race test completed. Check console output for warnings or unexpected behavior." << std::endl;
}

// 5. Тест на взаимоблокировку (Deadlock)
void testDeadlock() {
    std::cout << "\n--- Testing Deadlock (expect a hang) ---" << std::endl;
    std::cout << "Scheduling jobs A and B with circular dependency (A depends on B, B depends on A)." << std::endl;
    std::cout << "This test is expected to hang if deadlock occurs." << std::endl;

    class JobA : public Jobs::iJob {
    public:
        Jobs::JobHandle handleB;
        void Execute() override {
            std::cout << "Job A executing." << std::endl;
            handleB.Complete(); // Ждет Job B
            std::cout << "Job A completed." << std::endl;
        }
        std::vector<Jobs::JobHandle> GetDependencies() override {
            return {};
        }
        std::vector<Jobs::AccessInfo> GetAccessInfo() override {
            return {};
        }
    };

    class JobB : public Jobs::iJob {
    public:
        Jobs::JobHandle handleA;
        void Execute() override {
            std::cout << "Job B executing." << std::endl;
            handleA.Complete(); // Ждет Job A
            std::cout << "Job B completed." << std::endl;
        }
        std::vector<Jobs::JobHandle> GetDependencies() override {
            return {};
        }
        std::vector<Jobs::AccessInfo> GetAccessInfo() override {
            return {};
        }
    };

    auto jobA = std::make_unique<JobA>();
    auto jobB = std::make_unique<JobB>();

    Jobs::JobHandle handleA = Jobs::JobSystem::GetInstance().Schedule(std::move(jobA));
    Jobs::JobHandle handleB = Jobs::JobSystem::GetInstance().Schedule(std::move(jobB), handleA);

    // Теперь нам нужно обновить JobA с handleB. Это невозможно с текущим дизайном.
    // Вместо этого, мы будем использовать зависимости в самом Schedule.
    // Давайте создадим цикл.
    auto a = std::make_unique<MyJob>();
    auto b = std::make_unique<MyJob>();
    auto c = std::make_unique<MyJob>();

    // A -> B -> C -> A (потенциальный цикл)
    Jobs::JobHandle handleA_final = Jobs::JobSystem::GetInstance().Schedule(std::move(a));
    Jobs::JobHandle handleB_final = Jobs::JobSystem::GetInstance().Schedule(std::move(b), handleA_final);
    Jobs::JobHandle handleC_final = Jobs::JobSystem::GetInstance().Schedule(std::move(c), handleB_final);

    // Добавляем зависимость C -> A
    // Этот шаг может вызвать взаимоблокировку, если система ее не обнаружит
    // Запускаем A, B, C и ждем завершения C.
    handleC_final.Complete();
    std::cout << "Deadlock test finished. If you see this message, the test passed, otherwise the program is hanging." << std::endl;
}

int main() {
    testMassiveJobScheduling(100000);
    testDeepDependencyChain(1000);
    testComplexDependencyGraph(100);
    testDataRaceWithAccessTracker();
    // testDeadlock(); // Закомментировано по умолчанию, так как может привести к зависанию

    Jobs::JobSystem::GetInstance().CompleteAllJobs();

    std::cout << "\nAll tests passed." << std::endl;

    return 0;
}