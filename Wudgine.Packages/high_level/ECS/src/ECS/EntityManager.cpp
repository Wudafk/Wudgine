#include "../../include/ECS/Entity/EntityManager.hpp"
#include "../../include/ECS/World/World.hpp"
#include "ECS/systems/DynamicBufferSystem.hpp"
#include "../../include/ECS/DynamicBuffer/DynamicBufferSystemMethodsAPI.hpp"

using namespace ECS;

EntityManager::EntityManager(std::shared_ptr<Wu::DI::DIContainer> container) : _container(container) {
    _registry = std::make_shared<entt::registry>();
//    container.registerSingleton(_registry);
//    _dynamicBufferSystemMethodsApi = std::make_shared<DynamicBufferSystemMethodsAPI>(dynamicBufferSystem);
}

// Implement createEntity() to return Entity
Entity EntityManager::createEntity() {
    Entity newEntity = _registry->create(); // entt::registry::create() returns Entity
    std::cout << "ECS World: Created entity " << static_cast<uint32_t>(newEntity) << std::endl;
    return newEntity;
}

//void* EntityManager::_getDynamicBufferSystemRawPtr() {
//    auto dynamicBufferSystem = _container.getRaw<Core::World>()->getSystemManager().RegisterSystem<DynamicBufferSystem>();
//    return static_cast<void*>(dynamicBufferSystem.get());
//}

//template void EntityManager::_injectDynamicBufferSystemMethodsApi<Test_DynamicBuffer::MyBufferElementData>(
//        DynamicBuffer<Test_DynamicBuffer::MyBufferElementData>&, Entity
//);

//template<typename TBufferElementData>
//void EntityManager::_injectDynamicBufferSystemMethodsApi(DynamicBuffer<TBufferElementData>& buffer, Entity entity) {
//    // 1. Получаем экземпляр системы из контейнера.
//    // Это и есть тот самый "момент разрешения зависимости".
//    auto dynamicBufferSystem = _container.getRaw<Core::World>()->getSystemManager().RegisterSystem<DynamicBufferSystem>();
//
////    auto system = _container.get<DynamicBufferSystem>();
//
//    if (!system) {
//        DEBUG::Error("DynamicBufferSystem not found in DIContainer!");
//        return;
//    }
//
//    // 2. Создаем лямбда-функцию, которая захватывает shared_ptr системы.
//    auto func = [dynamicBufferSystem](Entity ent, const TBufferElementData& data) {
//        dynamicBufferSystem->addPushBackCommand<TBufferElementData>(ent, data);
//    };
//
//    // 3. Вызываем bind на буфере, передавая ему эту лямбда-функцию.
//    buffer.bind(func, entity);
//}

void EntityManager::destroyEntity(Entity p_entity) {
    if (!_registry->valid(p_entity)) {
        // ...
        return;
    }

    // Ищем компонент-контейнер
    if (auto* collection = _registry->try_get<SharedComponentCollection>(p_entity)) {
        std::vector<SharedComponentCollectionItem> itemsToRemove;
        for (const auto& item : collection->sharedComponents) {
            _sharedComponentManager.removeSharedComponent(item.dataHash);
        }
        _registry->remove<SharedComponentCollection>(p_entity);
    }

    _registry->destroy(p_entity);
}

bool EntityManager::isValid(Entity p_entity) const {
    auto isValid = _registry->valid(p_entity);
    return isValid;
}



// template<typename Component>
// const Component& CoreECSWorld::getComponent(Entity entityId) const {
//     if (!registry.valid(entityId)) {
//         throw std::runtime_error("Attempted to get const component from an invalid entity.");
//     }
//     if (!registry.all_of<Component>(entityId)) {
//         throw std::runtime_error("Entity does not have const component: " + std::string(typeid(Component).name()));
//     }
//     return registry.get<Component>(entityId);
// }
