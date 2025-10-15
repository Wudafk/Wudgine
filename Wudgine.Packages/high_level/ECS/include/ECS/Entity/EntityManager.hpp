#pragma once

#include <entt/entt.hpp>
#include "DI/DIContainer.hpp"
#include "ECS/SharedComponentManager.hpp"
#include "ECS/components/SharedComponentCollection.hpp"
#include "Utils/EntityUtils.hpp"
//#include "ECS/DynamicBufferSystemMethodsAPI.hpp"
//#include "ECS/systems/DynamicBufferSystem.hpp"
#include "../DynamicBuffer/DynamicBuffer.hpp"
//#include "ECS/SystemManager.hpp"
#include "Entity.hpp"

#include "../DynamicBuffer/iDynamicBufferMethodsInjector.hpp"

namespace ECS {
//    class SystemManager;

    class EntityManager {
    private:
        std::shared_ptr<Wu::DI::DIContainer> _container;
        std::shared_ptr<entt::registry> _registry;

        SharedComponentManager _sharedComponentManager;
        // Инстанс API для инъекции
    public:
        explicit EntityManager(std::shared_ptr<Wu::DI::DIContainer> container);

        std::shared_ptr<entt::registry> getRegistry() {
            return _registry;
        }

        SharedComponentManager &getSharedComponentManager() { return _sharedComponentManager; }

        // Перегрузка для шейдер компонентов с данными
        template<typename SharedComponent, typename... Args>
        std::enable_if_t<
                std::is_base_of<ECS::iSharedComponentData, SharedComponent>::value &&
                !std::is_empty_v<SharedComponent>, size_t>
        addComponent(Entity p_entity, Args &&... p_args) {
            if (!_registry->valid(p_entity)) {
                return 0;
            }
            size_t typeHash = std::hash<std::type_index>{}(typeid(SharedComponent));

#if defined(DEBUG_BUILD) && DEBUG_BUILD == 1
            // Проверяем, есть ли уже компонент данного типа на сущности
            if (auto* collection = _registry->try_get<SharedComponentCollection>(p_entity)) {
                for (const auto& item : collection->sharedComponents) {
                    if (item.typeHash == typeHash) {
                        // Если компонент такого типа уже существует, выбрасываем исключение
                        DEBUG::Throw("Component of this type already exists on entity with id = `" + std::to_string(EntityUtils::GetEntityId(p_entity)) + "`.");
                        return 0;
                    }
                }
            }
#endif
            size_t dataHash = _sharedComponentManager.addSharedComponent<SharedComponent>(std::forward<Args>(p_args)...);
            auto &sharedCollection = _registry->get_or_emplace<SharedComponentCollection>(p_entity);
            sharedCollection.sharedComponents.insert({typeHash, dataHash});
            return dataHash;
        }

        // Перегрузка для компонентов с данными
        template<typename Component, typename... Args>
        std::enable_if_t<
                !std::is_base_of<ECS::iSharedComponentData, Component>::value &&
                !std::is_empty_v<Component>, Component &>
        addComponent(Entity entityId, Args &&... args) {
            if (!_registry->valid(entityId)) {
                DEBUG::Log("Attempted to add component to an invalid entityId: "
                             + std::to_string(static_cast<uint32_t>(entityId)));
            }
            return _registry->emplace<Component>(entityId, std::forward<Args>(args)...);
        }

//        void* _getDynamicBufferSystemRawPtr();

        // Вспомогательный метод для инъекции. Его реализация будет в .cpp файле.
//        template<typename TBufferElementData>
//        void _injectDynamicBufferSystemMethodsApi(DynamicBuffer<TBufferElementData>& buffer, Entity entity);

//
//        template<typename TBufferElementData>
//        std::enable_if_t<
//                std::is_base_of<iBufferElementData, TBufferElementData>::value &&
//                !std::is_empty_v<TBufferElementData>, DynamicBuffer<TBufferElementData> &>
//        addBuffer(Entity entity) {
////            static_assert(std::is_base_of_v<iDynamicBufferBase<TComponent>, TBufferComponent>, "TBuffer must inherit from iDynamicBufferBase<T>");
//            // 1. Проверяем, существует ли буфер на сущности
//            if (_registry->any_of<DynamicBuffer<TBufferElementData>>(entity)) {
//                // Если буфер уже существует, просто возвращаем его
//                return _registry->get<DynamicBuffer<TBufferElementData>>(entity);
//            }
//
//            // Создаем компонент
//            auto& buffer = _registry->emplace<DynamicBuffer<TBufferElementData>>(entity);
////            buffer.bind(_getDynamicBufferSystemRawPtr(), entity);
//            // ✅ Здесь мы вызываем приватный метод, который разрешает зависимость в рантайме
////            _injectDynamicBufferSystemMethodsApi(buffer, entity);
//            // ✅ Вызываем инжектор, не зная его реализации
//            _bufferInjector.inject(&buffer, entity);
//
//
////            // Добавляем первый элемент
////            buffer.push_back(value);
//
//            return buffer;
//        }

//        // Специализация для DynamicBuffer
//        template<typename TBufferComponent, typename TComponent, typename... Args>
//        std::enable_if_t<
//                std::is_base_of<ECS::iDynamicBufferBase<TComponent>, TBufferComponent>::value &&
//                !std::is_empty_v<TBufferComponent>, TBufferComponent &>
//        addComponent(Entity entity, const TBufferComponent& value) {
//            static_assert(std::is_base_of_v<iDynamicBufferBase<TComponent>, TBufferComponent>, "TBuffer must inherit from iDynamicBufferBase<T>");
//
//            // Создаем компонент
//            auto& buffer = _registry->emplace<TBufferComponent>(entity);
//
//            _injectDynamicBufferSystemMethodsApi(buffer);
//
//
//            // Добавляем первый элемент
//            buffer.push_back(value);
//
//            return buffer;
//        }

        // Перегрузка для пустых компонентов
        template<typename Component, typename... Args>
        std::enable_if_t<
                !std::is_base_of<ECS::iSharedComponentData, Component>::value &&
                std::is_empty_v<Component>, void>
        addComponent(Entity entityId, Args &&... args) {
            if (!_registry->valid(entityId)) {
                DEBUG::Log("Attempted to add component to an invalid entityId: "
                             + std::to_string(static_cast<uint32_t>(entityId)));
            }
            _registry->emplace<Component>(entityId, std::forward<Args>(args)...);
        }


        template<typename Component>
        bool hasComponent(Entity entityId) const {
            return _registry->all_of<Component>(entityId);
        }

        template<typename Component>
        Component &getComponent(Entity entityId) {
            if (!_registry->valid(entityId)) {
                DEBUG::Error(
                        "Attempted to get component from an invalid entityId:" +
                        std::to_string(static_cast<uint32_t>(entityId)
                        ));
            }

            if (!_registry->all_of<Component>(entityId)) {
                DEBUG::Error(
                        "Error: Attempted to remove component from an invalid entityId: " +
                        std::to_string(static_cast<uint32_t>
                                       (entityId)));
            }
            return _registry->get<Component>(entityId);
        }

        template<typename Component>
        std::enable_if_t<!std::is_base_of_v<ECS::iSharedComponentData, Component>>
        removeComponent(Entity p_entity) {
            if (!_registry->valid(p_entity)) {
                // Логирование или исключение для невалидной сущности
                return;
            }
            _registry->remove<Component>(p_entity);
        }

        template<typename Component>
        std::enable_if_t<std::is_base_of_v<ECS::iSharedComponentData, Component>>
        removeComponent(Entity p_entity) {
            if (!_registry->valid(p_entity)) {
                return;
            }

            if (auto *collection = _registry->try_get<SharedComponentCollection>(p_entity)) {
                size_t typeHash = std::hash<std::type_index>{}(typeid(Component));

                std::vector<SharedComponentCollectionItem> itemsToRemove;
                for (const auto& item : collection->sharedComponents) {
                    if (item.typeHash == typeHash) {
                        itemsToRemove.push_back(item);
                    }
                }

                for (const auto& item : itemsToRemove) {
                    _sharedComponentManager.removeSharedComponent(item.dataHash);
                    collection->sharedComponents.erase(item);
                }

                // Если коллекция стала пустой, удаляем ее с сущности
                if (collection->sharedComponents.empty()) {
                    _registry->remove<SharedComponentCollection>(p_entity);
                }
            }
        }

        template<typename SharedComponent>
        SharedComponent *getSharedComponentData(Entity p_entity, const SharedComponent &p_data) {
            // Проверка валидности сущности
            if (!_registry->valid(p_entity)) {
                return nullptr; // Unity API не бросает исключений, возвращаем nullptr
            }

            // Ищем компонент-контейнер для разделяемых компонентов
            if (auto *collection = _registry->try_get<SharedComponentCollection>(p_entity)) {
                // Генерируем хеш из переданных данных
//            size_t hash = SharedComponentHasher<SharedComponent>{}(p_data);

                size_t typeHash = std::hash<std::type_index>{}(typeid(SharedComponent));

                std::vector<SharedComponentCollectionItem> itemsToRemove;
                for (const auto& item : collection->sharedComponents) {
                    if (item.typeHash == typeHash) {
                        return dynamic_cast<SharedComponent *>(_sharedComponentManager.getSharedComponent(item.dataHash));
                    }
                }

//            // Проверяем, существует ли хеш в коллекции сущности
//            if (collection->p_hashes.count(hash)) {
//                // Возвращаем указатель на разделяемый компонент из менеджера
//                return dynamic_cast<SharedComponent *>(_sharedComponentManager.getSharedComponent(hash));
//            }
            }
            return nullptr;
        }

        Entity createEntity();

        void destroyEntity(Entity coreEntityId);

        [[nodiscard]]
        bool isValid(Entity entity) const;

        size_t size() const {
            size_t entity_count = _registry->view<Entity>().size();
            return entity_count;
        }

    };
}

