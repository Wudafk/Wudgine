#include "../../include/ECS/Entity/EntityCommandBuffer.hpp"
#include "ECS/Entity/EntityManager.hpp"
#include <stdexcept>
#include <entt/entity/snapshot.hpp>
#include "Debug/Debug.hpp"
#include "Utils/EntityUtils.hpp"


namespace ECS {

    // Глобальная карта обработчиков.
    // Это карта, которая хранит функции-обработчики для каждого типа компонентов.
    static std::unordered_map<
        entt::id_type,
        std::function<void(entt::registry&, Entity, const std::any&)>
    > g_componentHandlers;

    void EntityCommandBuffer::registerComponentHandler(entt::id_type type_id, std::function<void(entt::registry&, Entity, const std::any&)> handler) {
        if (g_componentHandlers.find(type_id) != g_componentHandlers.end()) {
            DEBUG::Throw("Component handler for this type is already registered.");
            return;
        }
        g_componentHandlers[type_id] = std::move(handler);
    }

    void EntityCommandBuffer::clear() {
        _commands.clear();
    }

    void EntityCommandBuffer::playback(ECS::EntityManager& p_entityManager) {
        auto& registry = *p_entityManager.getRegistry();
        // Мапа для сопоставления временных ID с реальными
        std::unordered_map<Entity, Entity> stagedToMainMap;

        for (const auto& command : _commands) {
            switch (command->type) {
                case CommandType::CREATE_ENTITY: {
                    auto& createCommand = static_cast<const CreateEntityCommand&>(*command);
                    Entity new_entity = registry.create();
                    stagedToMainMap[createCommand.staged_entity] = new_entity;
                    break;
                }
                case CommandType::DESTROY_ENTITY: {
                    auto& destroyCommand = static_cast<const DestroyEntityCommand&>(*command);
                    Entity entity_to_destroy = stagedToMainMap.count(destroyCommand.entity) ?
                                                     stagedToMainMap.at(destroyCommand.entity) : destroyCommand.entity;

                    if (registry.valid(entity_to_destroy)) {
                        registry.destroy(entity_to_destroy);
                    }
                    break;
                }
                case CommandType::ADD_COMPONENT: {
                    auto& addCommand = static_cast<const AddComponentCommand&>(*command);
                    Entity entity_to_modify = stagedToMainMap.count(addCommand.entity) ?
                                                    stagedToMainMap.at(addCommand.entity) : addCommand.entity;

                    if (registry.valid(entity_to_modify)) {
                        auto handler_it = g_componentHandlers.find(addCommand.component_type);
                        if (handler_it != g_componentHandlers.end()) {
                            handler_it->second(registry, entity_to_modify, addCommand.component_data);
                        } else {
                            DEBUG::Throw("Component handler not found for registered type.");
                        }
                    }
                    break;
                }
                default:
                    break;
            }
        }
        clear();
    }
}