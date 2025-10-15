// Добавьте этот файл:
// ECS/iSystemWrapper.hpp
#pragma once

#include <entt/entt.hpp>

namespace ECS {
    // Базовый класс для полиморфных оберток систем
    class iSystemWrapper {
    public:
        virtual ~iSystemWrapper() = default;
        virtual void update(entt::registry& registry, double dt) = 0;
    };
}