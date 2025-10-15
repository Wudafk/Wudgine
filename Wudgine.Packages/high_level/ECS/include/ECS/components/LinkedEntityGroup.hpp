#pragma once

#include <entt/entt.hpp>
#include <vector>
#include "../Entity/Entity.hpp"
#include "ECS/api/iComponent.hpp"

namespace ECS {
    // Компонент, содержащий список сущностей для группового уничтожения
    struct LinkedEntityGroup : iComponent<LinkedEntityGroup, ID(ECS, LinkedEntityGroup)> {
        std::vector<Entity> entities;
    };
    
    // Временный компонент-маркер для отложенного уничтожения
    struct OnDestroyTag : iComponent<OnDestroyTag, ID(ECS, OnDestroyTag)> {};
}
