#pragma once

#include <utility>
#include <vector>
#include <memory>
#include <typeindex>
#include <unordered_map>
#include <string>
#include <iostream>

#include "ECS/SystemGroup/ReturnType.hpp"
#include "../System/SystemMetadata.hpp"
#include "ECS/System/SystemSorter.hpp"
#include "Debug/Debug.hpp"
#include "../System/iSystem.hpp"
#include "Utils/EntityUtils.hpp"
#include "iSystemGroup.hpp"

using namespace ECS;

namespace ECS {
    class SystemState;

    class SystemGroup : public iSystemGroup<Sorting<>> {
    public:
        explicit SystemGroup(const std::type_index &type, std::string name) : iSystemGroup(type, name) {}

    };
}
