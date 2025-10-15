#pragma once

#include <functional>

#include "ECS/System/iSystem.hpp"
#include "entt/entt.hpp"

namespace ECS {
    class SystemState;

    using ReturnType = std::function<void(iBaseSystem*, entt::registry &, double, const SystemState &)>;
}