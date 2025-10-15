#pragma once

#include <functional>

#include <entt/entt.hpp>
#include <entt/meta/meta.hpp>

namespace JsonSerialization {
    namespace NlohmannJsonUtils {
        using ComponentCallback = std::function<void(entt::entity, const entt::meta_type &, entt::meta_any &)>;
        using ComponentCallbackRaw = std::function<void(entt::entity, const entt::meta_type, void *)>;
        using FieldCallback = std::function<void(entt::entity, entt::id_type, const entt::meta_data &,
                                                 const entt::meta_any &)>;


        void ReflectEntityComponents(const entt::registry &registry, entt::entity entity,
                                            ComponentCallback on_component);

        void ReflectEntityComponentsRaw(const entt::registry &registry, entt::entity entity,
                                               ComponentCallbackRaw on_component);

        void ReflectEntityComponentsRaw2(const entt::registry *registry, entt::entity entity,
                                                ComponentCallbackRaw on_component);

        void ReflectComponentFields(entt::entity entity, entt::meta_any &instance,
                                           const entt::meta_type &meta_type, FieldCallback on_field);
    }
}