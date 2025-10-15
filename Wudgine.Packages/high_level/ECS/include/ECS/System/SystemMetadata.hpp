#pragma once

#include <typeindex>

#include "Utils/EntityUtils.hpp"

namespace ECS {
    /**
     * @brief Структура для хранения метаданных системы (имя и тип).
     */
    struct SystemMetadata {
        std::string name;
        std::type_index type;

        double requiredInterval = 0.0; // Требуемый интервал между вызовами (в секундах). 0.0 = каждый кадр.
        double lastUpdateTime = 0.0; // Время последнего успешного вызова (накопительное время).

        // Явный конструктор, чтобы гарантировать инициализацию type
        SystemMetadata(const std::type_index &systemType, const double requiredInterval) : type(systemType),
            requiredInterval(requiredInterval) {
            name = EntityUtils::demangle(systemType.name());
        }
    };
}
