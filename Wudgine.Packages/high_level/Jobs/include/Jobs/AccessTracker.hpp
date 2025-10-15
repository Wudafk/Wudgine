#pragma once

#include <cstdint>
#include <mutex>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "Jobs/JobHandle.hpp"

namespace Jobs {

    // Тип доступа
    enum class AccessType {
        ReadOnly,
        ReadWrite
    };

    // Информация о запрошенном доступе к ресурсу
    struct AccessInfo {
        uint64_t resourceId;
        AccessType accessType;
    };

    // Структура для отслеживания состояния доступа к ресурсу
    struct ResourceAccessInfo {
        JobHandle writerJob; // Задание, которое пишет в ресурс
        std::unordered_set<uint64_t> readerJobs; // Задания, которые читают ресурс
    };

    class AccessTracker {
    public:
        // Возвращает единственный экземпляр
        static AccessTracker& GetInstance();

        // Регистрирует доступ для нового задания и возвращает JobHandle зависимостей
        JobHandle GetAccess(uint64_t p_resourceId, AccessType p_accessType);

        // Регистрирует JobHandle задания
        void RegisterJob(uint64_t p_jobId, const std::vector<AccessInfo>& p_accessInfo);

        // Сообщает о завершении задания и освобождает ресурсы
        void ReleaseJob(uint64_t p_jobId);

    private:
        AccessTracker() = default;
        ~AccessTracker() = default;
        AccessTracker(const AccessTracker&) = delete;
        AccessTracker& operator=(const AccessTracker&) = delete;

        std::unordered_map<uint64_t, ResourceAccessInfo> _accessMap;
        std::unordered_map<uint64_t, std::vector<AccessInfo>> _jobResourceMap;
        std::mutex _accessMutex;
    };
}