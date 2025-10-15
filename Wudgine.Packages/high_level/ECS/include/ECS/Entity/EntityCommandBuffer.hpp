#pragma once

#include <entt/entt.hpp>
#include <vector>
#include <functional>
#include <memory>
#include <any>
#include <unordered_map>
#include "Entity.hpp"

namespace ECS {
    class EntityManager;

    enum class CommandType {
        CREATE_ENTITY,
        DESTROY_ENTITY,
        ADD_COMPONENT,
    };

    struct BaseCommand {
        CommandType type;
        Entity entity;
        virtual ~BaseCommand() = default;
    };

    struct CreateEntityCommand : BaseCommand {
        Entity staged_entity;
        CreateEntityCommand(Entity e) : staged_entity(e) { type = CommandType::CREATE_ENTITY; }
    };

    struct DestroyEntityCommand : BaseCommand {
        explicit DestroyEntityCommand(Entity e) {
            type = CommandType::DESTROY_ENTITY;
            entity = e;
        }
    };

    struct AddComponentCommand : BaseCommand {
        std::any component_data;
        entt::id_type component_type;

        AddComponentCommand(Entity e, entt::id_type type_id, const std::any& data)
            : component_data(data), component_type(type_id) {
            this->type = CommandType::ADD_COMPONENT;
            this->entity = e;
        }
    };

    class EntityCommandBuffer {

    private:
        std::vector<std::unique_ptr<BaseCommand>> _commands;
//        std::unique_ptr<entt::registry> _stagingRegistry;
    public:
        static void registerComponentHandler(entt::id_type type_id, std::function<void(entt::registry&, Entity, const std::any&)> handler);

//        Entity createEntity();
//        void destroyEntity(Entity entity);
//
//        template<typename T, typename... Args>
//        void addComponent(Entity entity, Args&&... args);

//        // ✅ НОВЫЙ МЕТОД isValid
//        bool isValid(Entity entity) const {
//            // Проверяем, существует ли сущность в реестре И не помечена ли она для уничтожения в буфере
//            return _stagingRegistry->valid(entity);
//        }
        void clear();
        void playback(ECS::EntityManager& p_entityManager);


        inline Entity createEntity() {
//            if (!_stagingRegistry) {
//                _stagingRegistry = std::make_unique<entt::registry>(); // Use std::make_unique
//            }
//            Entity staged_entity = _stagingRegistry->create();
            Entity staged_entity = static_cast<Entity>(_commands.size() + 1);
//            std::vector<std::unique_ptr<BaseCommand>> _commands2;

            entt::registry reg;
            Entity newEntity = reg.create(); // entt::registry::create() returns Entity
            _commands.push_back(std::make_unique<CreateEntityCommand>(newEntity));
            return staged_entity;
        }

        inline void destroyEntity(Entity entity) {
            _commands.push_back(std::make_unique<DestroyEntityCommand>(entity));
        }

        template<typename T, typename... Args>
        inline void addComponent(Entity entity, Args&&... args) {
            _commands.push_back(std::make_unique<AddComponentCommand>(
                    entity,
                    entt::type_hash<T>::value(),
                    std::make_any<T>(std::forward<Args>(args)...)
            ));
        }
    };

}

//#include "EntityCommandBuffer.inl"