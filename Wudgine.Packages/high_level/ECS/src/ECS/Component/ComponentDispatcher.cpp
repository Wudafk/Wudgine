#pragma once

#include <entt/entt.hpp>
#include <iostream>
#include <unordered_map>
#include <functional>
#include "ECS/Component/ComponentDispatcher.hpp"

static Map map;
// static Array array;

Map &DispatcherMap::get2() {
    return map;
}

// Array &DispatcherMap::get() {
//     return array;
// }
