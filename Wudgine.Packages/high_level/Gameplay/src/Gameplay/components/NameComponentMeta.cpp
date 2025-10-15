#include <entt/entt.hpp>
#include <entt/meta/meta.hpp>

#include "Gameplay/components/Name.hpp" // Включаем сам компонент

namespace Gameplay {

    void RegisterNameComponentMeta() {
        // entt::meta_factory<Gameplay::NameComponent>()
        //     .type(entt::hashed_string("NameComponent"))
        //     .ctor<>()
        //     .data<&NameComponent::name>(entt::hashed_string("position"));
    }

} // namespace Gameplay