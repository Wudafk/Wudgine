#pragma once
#include "entt/entity/entity.hpp"

namespace EntityUtils {
    std::uint32_t GetEntityId(entt::entity p_entity);
    std::string demangle(const char* name);

}
