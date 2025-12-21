#include "../../include/ECS/World/World.hpp"
#include "ECS/System/iSystem.hpp"
#include "ECS/systems/EntityCommandBufferSystem.hpp"
#include "../../include/ECS/DynamicBuffer/DynamicBufferMethodsInjector.hpp"
#include "ECS/systems/LinkedEntityGroupDestroySystem.hpp"

#include <iostream>
#include <typeinfo>
#include <stdexcept> // For std::runtime_error (good practice for not-found IDs)

namespace ECS {
    World::World()
        : _container(std::make_shared<Wu::DI::DIContainer>()) {
        _w();
        auto systemManager = std::make_shared<SystemManager>(_container);
        auto entityManager = std::make_shared<EntityManager>(_container);
        auto reactiveSystemManager = std::make_shared<ReactiveSystemManager>(_container, *entityManager);

        _container->Register(entityManager);
        this->dynamicBufferSystem = systemManager->RegisterSystem<ECS::DynamicBufferSystem>();
        this->entityCommandBufferSystem = systemManager->RegisterSystem<ECS::EntityCommandBufferSystem>();

        //        auto dynamicBufferMethodsInjector = std::make_shared<ECS::DynamicBufferMethodsInjector>(*dynamicBufferSystem);

        //        auto dynamicBufferMethodsInjector = _container.ResolveAndConstruct<ECS::DynamicBufferMethodsInjector>()
        //        _container.registerSingleton<ECS::DynamicBufferMethodsInjector>(dynamicBufferMethodsInjector);

        this->systemManager = systemManager; //.get();
        this->reactiveSystemManager = reactiveSystemManager; //.get();
        this->entityManager = entityManager; //.get();


        //        _systemManager(),
        //                _entityManager(_container)
        //                    ;
        ////
        ////                    _systemManager = std::make_shared<SystemManager>(_container);
        ////                    _entityManager = std::make_shared<EntityManager>(_container, _registry, this);
        //        _systemManager.SetupGroups();
        //        _systemManager.SetupGroups();
        //        _systemManager.SetupGroups();
        //        _systemManager.SetupGroups();
        this->systemManager->RegisterSystem<ECS::LinkedEntityGroupDestroySystem>(); //TODO:!!

        this->systemManager->SetupGroups();
    }

    World::~World() {
        // delete &_worldFactory; // Это не нужно, потому что WorldFactory создается вместе с CoreECSWorld
    }

    SystemState World::createSystemState() {
        ECS::SystemState systemState = {
            .container = *(_container),
            //                .world = *this,
            .entityManager = *(entityManager),
            .dynamicBufferSystem = *(dynamicBufferSystem),
            .entityCommandBufferSystem = *(entityCommandBufferSystem),
            .entityManagerPtr = entityManager,
            .systemManager = *systemManager,
            .systemManagerPtr = systemManager,
        };
        return systemState;
    }

    void World::Update(double deltaTime) {
        // DEBUG::Log("[CHECK]: World::Update");
        _w();
        // Создаем SystemState на каждый кадр
        ECS::SystemState systemState = createSystemState();
        // Вызываем обновление SystemManager, передавая ему SystemState
        systemManager->Update(*entityManager->getRegistry(), deltaTime, systemState);
    }

    WorldFactory &World::getWorldFactory() { return _worldFactory; }

    std::shared_ptr<SystemManager> World::getSystemManager() {
        return systemManager;
    }

    std::shared_ptr<EntityManager> World::getEntityManager() {
        return entityManager;
    }

    std::shared_ptr<Wu::DI::DIContainer> World::getContainer() { return _container; }
    /*
    // Implement createEntity to return int
    int CoreECSWorld::createEntity() { // RETURN TYPE CHANGED TO int
        Entity newEntity = registry.create();
        // Assuming Godot ID is simply the Entity as uint32_t for now
        // In a real project, you might have a mapping component:
        // registry.emplace<GodotIDComponent>(newEntity, GodotIDManager::getUniqueGodotID());
        // For now, we'll just cast the Entity as its numeric ID
        return static_cast<int>(static_cast<uint32_t>(newEntity));
    }

    void CoreECSWorld::destroyEntity(int godotEntityId) { // Parameter name changed
        // This assumes godotEntityId can be cast back to Entity directly
        // If you have a Godot ID mapping, you'd look up the Entity first
        Entity entityToDestroy = static_cast<Entity>(static_cast<uint32_t>(godotEntityId));
        registry.destroy(entityToDestroy);
    }
    */

    // New method implementation
    //    Entity World::getCoreEntityId(int godotEntityId) const { // Method name and parameter name changed
    //        // This is a placeholder. In a real scenario, you'd probably
    //        // iterate entities with a GodotIDComponent or have a reverse map.
    //        // For now, assume a direct cast.
    //        return static_cast<Entity>(static_cast<uint32_t>(godotEntityId));
    //    }
    //
    //// This method was already correct in terms of return type (int)
    //    int World::getGodotEntityId(Entity coreEntityId) const { // Parameter name changed
    //        // Заглушка. В реальной игре здесь будет логика получения Godot ID.
    //        return static_cast<int>(static_cast<uint32_t>(coreEntityId));
    //    }

    // New method implementations
    //    std::string World::getEntityName(Entity coreEntityId) const { // Method name and parameter name changed
    //        // This assumes you have a NameComponent for entities
    //        // If not, you'd need to add one or handle this differently.
    //        // For now, return a placeholder.
    //        // Example with NameComponent:
    //        // if (registry.all_of<NameComponent>(coreEntityId)) {
    //        //     return registry.get<NameComponent>(coreEntityId).name;
    //        // }
    //        return "Entity_" + std::to_string(static_cast<uint32_t>(coreEntityId));
    //    }
    //
    //    void
    //    World::setEntityName(Entity coreEntityId, const std::string &name) { // Method name and parameter name changed
    //        // This assumes you have a NameComponent for entities
    //        // Example with NameComponent:
    //        // if (registry.all_of<NameComponent>(coreEntityId)) {
    //        //     registry.get<NameComponent>(coreEntityId).name = name;
    //        // } else {
    //        //     registry.emplace<NameComponent>(coreEntityId, name);
    //        // }
    //        std::cout << "Setting name for Entity_" << static_cast<uint32_t>(coreEntityId) << " to " << name << std::endl;
    //    }


    /*

        void CoreECSWorld::registerComponentSerializer(std::unique_ptr<iNetworkComponentSerializer> serializer) {
            std::type_index type = serializer->getComponentTypeIndex();
            componentTypeRegistry.registerTypeByIndex(type);
            componentSerializers[type] = std::move(serializer);
            //componentSerializers.emplace(type, std::move(serializer)); // Using emplace for efficiency
            //componentSerializers.insert(std::make_pair(type, std::move(serializer)));

            std::cout << "Registered serializer for component: " << type.name() << std::endl;
        }

    */
    /*
    WorldNetworkPacket CoreECSWorld::getReplicatedWorldState() const {
        WorldNetworkPacket packet;
        packet.numEntities = 0;

        auto view = registry.view<NetworkReplicated>();
        for (auto entityId : view) {
            NetworkEntityUpdate entityUpdate;
            entityUpdate.entityId = static_cast<uint32_t>(entityId);

            for (const auto& pair : componentSerializers) {
                const auto& serializer = pair.second;

                std::optional<NetworkComponentData> compData =
                    serializer->serializeComponent(registry, entityId, componentTypeRegistry);

                if (compData) {
                    entityUpdate.components.push_back(*compData);
                }
            }

            if (!entityUpdate.components.empty()) {
                packet.entityUpdates.push_back(std::move(entityUpdate));
                packet.numEntities++;
            }
        }
        return packet;
    }
        */
}
