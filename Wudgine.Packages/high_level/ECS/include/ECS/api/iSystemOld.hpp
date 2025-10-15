#pragma once

#include <entt/entt.hpp>

namespace ECS {


    template<typename... Tgs>
    struct iSystemOld : public iBaseSystem {
        using TagList = internal::TypeList<Tgs...>;
    };
}
