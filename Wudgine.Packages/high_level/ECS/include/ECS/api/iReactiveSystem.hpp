#pragma once

#include "entt/entt.hpp"

namespace ECS {

    class iBaseReactiveSystem {
    };

    template <typename... Args>
    class iReactiveSystem : public ECS::SystemConfigParser<Args...>, public iBaseReactiveSystem {
    public:
        virtual ~iReactiveSystem() = default;
        virtual void subscribe(entt::registry& registry) = 0;
    };
}