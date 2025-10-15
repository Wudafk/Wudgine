#pragma once

#include "iBaseSystemGroup.hpp"
#include "ReturnType.hpp"
#include "../System/iSystem.hpp"
// #include "SystemGroup.hpp"

using namespace ECS;

namespace ECS {
    template<typename... TArgs>
    class iSystemGroup : public SystemConfigParser<TArgs...>, public iBaseSystemGroup {
    public:
        explicit iSystemGroup(const std::type_index &type, std::string name) : iBaseSystemGroup(type, name) {}
    };
}
