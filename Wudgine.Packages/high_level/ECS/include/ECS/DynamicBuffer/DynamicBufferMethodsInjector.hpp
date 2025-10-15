#pragma once

#include <entt/entt.hpp>
#include "iDynamicBufferMethodsInjector.hpp"
#include "../systems/DynamicBufferSystem.hpp"
#include "DynamicBuffer.hpp"
#include "DI/DIContainer.hpp"

namespace ECS {

    // Класс, который реализует инъекцию методов
    class DynamicBufferMethodsInjector final : public iDynamicBufferMethodsInjector {
    private:
        DynamicBufferSystem &_dynamicBufferSystem;

    public:
        // ✅ Внедряем зависимость через конструктор
        explicit DynamicBufferMethodsInjector(DynamicBufferSystem & p_dynamicBufferSystem)
                : _dynamicBufferSystem(p_dynamicBufferSystem) {}

        // Реализация виртуального метода
        void inject(void* bufferInstance, Entity entity) override {
           auto* iBuffer = static_cast<ECS::iBaseDynamicBuffer*>(bufferInstance);
           auto* bufferSystem = static_cast<void*>(&_dynamicBufferSystem);

//            iBuffer->bind(bufferSystem, entity);
            // Эта сложная логика нужна из-за того, что мы используем void* и type_index
            // для инъекции в шаблонный класс.
            // Можно использовать std::unordered_map для сопоставления типов.
            // Например:
            // if (bufferType == typeid(DynamicBuffer<MyBufferElementData>)) {
            //   auto* typedBuffer = static_cast<DynamicBuffer<MyBufferElementData>*>(bufferInstance);
            //   typedBuffer->bind(this->createPushBackFunc<MyBufferElementData>(), entity);
            // }
        }
    };
}