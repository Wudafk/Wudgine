#pragma once
#include <tuple>

namespace ECS {
    template<
        typename TWith = std::tuple<>,
        typename TExclude = std::tuple<>,
        typename TAny = std::tuple<>,
        typename TTag = std::tuple<>
    >
    struct EntityQueryFilter {
        using With = TWith;
        using Exclude = TExclude;
        using Any = TAny;
        using Tag = TTag;
    };
}
