#pragma once

#include <entt/entt.hpp>
#include <typeindex>
#include <memory>

namespace ECS {

    // Класс-интерфейс для инъекции методов в DynamicBuffer
    class iDynamicBufferMethodsInjector {
    public:
        virtual ~iDynamicBufferMethodsInjector() = default;

        // Виртуальный метод, который будет вызываться EntityManager'ом
        // Он принимает указатель на базовый буфер и его тип
        virtual void inject(void* bufferInstance, Entity entity) = 0;
    };
}
