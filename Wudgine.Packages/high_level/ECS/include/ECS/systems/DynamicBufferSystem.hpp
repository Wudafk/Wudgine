#pragma once

#include <entt/entt.hpp>

#include "ECS/System/iSystem.hpp"
#include "ECS/System/SystemDependencyTraits.hpp"
#include "../Entity/EntityManager.hpp"
#include "ECS/groups.hpp"
#include "../System/SystemState.hpp"

namespace ECS {

// class DynamicBufferSystem;

//     Вспомогательная структура для хранения команды
    struct DynamicBufferCommand {
        std::function<void(EntityManager&)> command;
//        Entity entity;
//        std::type_index componentType;
//        std::function<void()> command;
    };

    class DynamicBufferSystem : public iSystem<Sorting<UpdateInGroup<EndSimulationGroup>>, Filter<With<>>, Constructor<EntityManager>> {
    private:
        // Очередь команд для отложенного выполнения
        std::vector<DynamicBufferCommand> _commandBuffer;

        std::shared_ptr<EntityManager> m_entityManager;
    public:
        // CONSTRUCTOR_ARGS_NEW(ECS::DynamicBufferSystem, ECS::EntityManager);
        // SYSTEM_DEPENDENCIES(UpdateInGroup<EndSimulationGroup>)


//        explicit DynamicBufferSystem(entt::registry &p_registry) : iBaseSystem(), _registry(p_registry) {}
        explicit DynamicBufferSystem(std::shared_ptr<EntityManager> p_entityManager) : iSystem(), m_entityManager(p_entityManager) {}

        // Метод для добавления команды в буфер
        template<typename T, typename TBufferComponent>
        void addPushBackCommand(Entity entity, const T &value) {
            // Лямбда-функция, которая будет выполнена позже
            _commandBuffer.push_back({
                                             entity,
                                             std::type_index(typeid(TBufferComponent)),
                                             [&, entity, value]() {
//                                                 if (!_entityManager.registry.all_of<TBufferComponent>(entity)) {
//                                                     DEBUG::Error(
//                                                             "DynamicBufferSystem: TBufferComponent not found on entity.");
//                                                     return;
//                                                 }
//                                                 auto &bufferComponent = _entityManager.registry.get<TBufferComponent>(entity);
//                                                 // Здесь предполагается, что TBufferComponent содержит член 'buffer'
//                                                 bufferComponent.buffer.push_back(value);
                                             }
                                     });
        }


        // This method will be the user-facing API for adding elements.
        template<typename TBufferElementData>
        void add(Entity entity, const TBufferElementData &value) {
            _commandBuffer.push_back({
                                             [this, entity, value](EntityManager& entityManager) {
                                                 auto& registry = *entityManager.getRegistry();
                                                 auto& bufferComponent = registry.get<DynamicBuffer<TBufferElementData>>(entity);
                                                 bufferComponent.data_.push_back(value);
                                             }
                                     });
        }

        template<typename TBufferElementData>
        std::enable_if_t<
                std::is_base_of<iBufferElementData, TBufferElementData>::value &&
                !std::is_empty_v<TBufferElementData>, DynamicBuffer<TBufferElementData> &>
        addBuffer(Entity entity) {
//            static_assert(std::is_base_of_v<iDynamicBufferBase<TComponent>, TBufferComponent>, "TBuffer must inherit from iDynamicBufferBase<T>");
            // 1. Проверяем, существует ли буфер на сущности
            if (m_entityManager->getRegistry()->any_of<DynamicBuffer<TBufferElementData>>(entity)) {
                // Если буфер уже существует, просто возвращаем его
                return m_entityManager->getRegistry()->get<DynamicBuffer<TBufferElementData>>(entity);
            }

            // Создаем компонент
            auto& buffer = m_entityManager->getRegistry()->emplace<DynamicBuffer<TBufferElementData>>(entity);
//            buffer.bind(_getDynamicBufferSystemRawPtr(), entity);
            // ✅ Здесь мы вызываем приватный метод, который разрешает зависимость в рантайме
//            _injectDynamicBufferSystemMethodsApi(buffer, entity);
            // ✅ Вызываем инжектор, не зная его реализации

//            // Создаем лямбду, которая захватывает `system` и вызывает его метод
//            auto system = this;
//            auto addCommandFunc = [system](Entity ent, const TBufferElementData& data) {
//                system->addPushBackCommand<TBufferElementData, DynamicBuffer<TBufferElementData>>(ent, data);
//            };
//
//            buffer.bind(this, addCommandFunc, entity);

//            auto* obj =
//            auto addPushBackCommand = [obj](Entity ent, const TBufferElementData& data) {
//                auto* typed = static_cast<DynamicBufferSystem*>(obj);
//                typed->addPushBackCommand(ent, data);
//            };

//            // Добавляем первый элемент
//            buffer.push_back(value);

            return buffer;
        }


        // Обновление системы, где выполняются все отложенные команды
        void Update(double deltaTime, const SystemState &systemState);

//        // Этот метод необходим для вашего общего цикла обновления,
//        // где `update` вызывает `Update(registry, ...)`
//        void Update(double deltaTime) override {
//            // Этот метод должен быть вызван с реестром, но в вашей архитектуре
//            // он, возможно, вызывается без него. Если так, используйте временный
//            // указатель на реестр, как показано выше.
//        }

    };
}
