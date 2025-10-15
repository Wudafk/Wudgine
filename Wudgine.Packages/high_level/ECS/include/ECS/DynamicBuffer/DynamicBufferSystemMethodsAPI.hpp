#pragma once

#include <entt/entt.hpp>
#include <functional>
#include <memory>

namespace ECS {
    template<typename T>
    using PushBackCommandFunc = std::function<void(entt::registry&, Entity, const T&)>;

    // Forward declaration of the core system
    // Тонкая прослойка, которая скрывает DynamicBufferSystem
    template<typename T>
    class DynamicBufferSystemMethodsAPI {
    private:
        // Ссылка на скрытую систему
        PushBackCommandFunc<T> _pushBackCommandFunc;
    public:
        explicit DynamicBufferSystemMethodsAPI(PushBackCommandFunc<T> p_pushBackCommandFunc) : _pushBackCommandFunc(p_pushBackCommandFunc) {}

//        template<typename T>
        void pushBack(entt::registry& registry, Entity entity, const T& value) {
            _pushBackCommandFunc(registry, entity, value);
        }

        // ... другие методы, например, resize
    };
}