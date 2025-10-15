#pragma once

#include "Entity.hpp"
#include "EntityManager.hpp"

#include "entt/entity/entity.hpp"

namespace ECS {
    class EntityManager;

    class EntityRef {
        Entity m_entity;
        std::shared_ptr<EntityManager> m_entityManager;

    public:
        explicit EntityRef(Entity entity, std::shared_ptr<EntityManager> p_entityManager)
            : m_entity(entity), m_entityManager(p_entityManager) {
            // DEBUG::Info("2 PFPFFPFPFP entity = " + std::to_string(EntityUtils::GetEntityId(entity)));
            DEBUG::Info("3 PFPFFPFPFP entity = " + std::to_string(EntityUtils::GetEntityId(m_entity)));

        }

        [[nodiscard]] Entity id() const { return m_entity; }

        template<typename T>
        [[nodiscard]] bool has() const {
            return m_entityManager->getRegistry()->template all_of<T>(m_entity);
        }

        template<typename T>
        decltype(auto) get() const {
            return m_entityManager->getRegistry()->template get<T>(m_entity);
        }

        template<typename T>
        decltype(auto) try_get() const {
            return m_entityManager->getRegistry()->template try_get<T>(m_entity);
        }

        explicit operator bool() const {
            return m_entity != entt::null;
        }
    };
}
