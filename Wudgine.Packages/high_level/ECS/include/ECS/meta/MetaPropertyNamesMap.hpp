#pragma once

#include <string>
#include <unordered_map>
#include "entt/core/hashed_string.hpp"

namespace ECS {
    namespace MetaPropertyNamesMap {
        inline std::unordered_map<entt::id_type, std::string> property_names;

        inline entt::id_type Register(std::string name) {
            entt::id_type type = entt::hashed_string(name.c_str());
            property_names[type] = name;
            return type;
        }

        inline std::string GetName(entt::id_type type) {
            return property_names[type];
        }
    }
}
