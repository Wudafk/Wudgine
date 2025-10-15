#include "entt/entity/entity.hpp"
#include "Utils/EntityUtils.hpp"

#include <cxxabi.h>
#include <string>

namespace EntityUtils {
    std::uint32_t GetEntityId(entt::entity p_entity) {
        std::uint32_t simple_cast_id = static_cast<std::uint32_t>(p_entity);
        return simple_cast_id;
    }

    std::string demangle(const char* name) {
        int status = -1;
        char* demangled = abi::__cxa_demangle(name, nullptr, nullptr, &status);
        std::string result(status == 0 ? demangled : name);
        if (demangled) {
            free(demangled);
        }
        return result;
    }
}
