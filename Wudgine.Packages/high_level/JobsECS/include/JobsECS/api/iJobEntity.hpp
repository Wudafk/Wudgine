// JobsECS/iJobEntity.hpp
#pragma once

#include "entt/entity/entity.hpp"
#include <entt/entt.hpp>

namespace JobsECS {
    class iJobEntity {
    public:
        virtual ~iJobEntity() = default;
        virtual void Execute(const entt::entity p_entity) = 0;
    };
}