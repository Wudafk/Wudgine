#include <entt/entt.hpp>
#include <iostream>
#include <functional>

#include "JsonSerialization/NlohmannJsonUtils.hpp"

#include "ECS/components/Parent.hpp"
#include "Debug/Debug.hpp"

namespace JsonSerialization {
    namespace NlohmannJsonUtils {
        // 🔧 Обход полей компонента
        void ReflectComponentFields(entt::entity entity, entt::meta_any &instance, const entt::meta_type &meta_type,
                                    FieldCallback on_field) {
            for (auto [field_id, field]: meta_type.data()) {
                // field_id is the entt::id_type
                if (!field) continue;

                // try {
                entt::meta_any value = field.get(instance);

                // // --- ВОТ ГДЕ ВЫ ДОЛЖНЫ ВСТАВИТЬ ЛОГИКУ ---
                // if (value.type() == entt::resolve<entt::entity>()) {
                //     // Если поле - это entt::entity, то конвертируем его в простой ID
                //     entt::entity entity_handle = value.cast<entt::entity>();
                //     std::uint32_t entity_id = static_cast<std::uint32_t>(entity_handle);
                //     Debug::Log("22 Entity ID from static_cast: " + std::to_string(entity_id), CREATE_CALLSTACK());
                //
                //     // Создаем meta_any с простым целым числом
                //     value = entt::meta_any{entity_id};
                // }
                // // --- КОНЕЦ ИЗМЕНЕНИЙ ---
                if (on_field) {
                    // Pass the field_id to the callback
                    on_field(entity, field_id, field, value);
                }
                // } catch (...) {
                //     std::cout << "7 Field: " << "\n";
                // }
            }
        }

        // New function to reflect components of a specific entity
        void ReflectEntityComponents(const entt::registry &registry, entt::entity entity,
                                     ComponentCallback on_component) {
            // Get the ID of entt::entity once
            const entt::id_type entity_type_id = entt::resolve<entt::entity>().id();

            for (auto [type_id, meta_type]: entt::resolve()) {
                auto *storage = registry.storage(type_id);
                // Corrected comparison: Use entt::resolve<entt::entity>().id()
                if (!storage || type_id == entity_type_id) {
                    // Corrected line
                    continue;
                }

                if (storage->contains(entity)) {
                    const void *raw = storage->value(entity);
                    entt::meta_any instance = meta_type.from_void(raw);

                    // // --- НОВЫЙ ДИАГНОСТИЧЕСКИЙ БЛОК ---
                    // if (meta_type.id() == entt::resolve<Core::ParentComponent>().id()) { // Замените на ваш компонент с entt::entity
                    //     auto& comp_ref = *(static_cast<Core::ParentComponent*>(const_cast<void*>(raw)));
                    //
                    //     std::uint32_t entity_id = static_cast<std::uint32_t>(comp_ref.parentEntityId);
                    //     // Debug::Log("33322 Entity ID from static_cast: " + std::to_string(entity_id), CREATE_CALLSTACK());
                    // }
                    // // --- КОНЕЦ ДИАГНОСТИЧЕСКОГО БЛОКА ---

                    if (on_component) {
                        on_component(entity, meta_type, instance);
                    }
                }
            }
        }


        // New function to reflect components of a specific entity
        void ReflectEntityComponentsRaw(const entt::registry &registry, entt::entity entity,
                                        ComponentCallbackRaw on_component) {
            // Get the ID of entt::entity once
            const entt::id_type entity_type_id = entt::resolve<entt::entity>().id();
            // Debug::Log( "0 ReflectEntityComponentsRaw: ", CREATE_CALLSTACK());

            for (auto [type_id, meta_type]: entt::resolve()) {
                // Debug::Log( "1 ReflectEntityComponentsRaw ReflectEntityComponents: " + std::to_string(static_cast<int>(type_id)), CREATE_CALLSTACK());

                auto *storage = registry.storage(type_id);

                // Corrected comparison: Use entt::resolve<entt::entity>().id()
                if (!storage || type_id == entity_type_id) {
                    // Corrected line
                    continue;
                }

                if (storage->contains(entity)) {
                    // const void* raw = storage->value(entity);
                    void *raw = const_cast<void *>(storage->value(entity));

                    // entt::meta_any instance = meta_type.from_void(raw);

                    if (on_component) {
                        on_component(entity, meta_type, raw);
                    }
                }
            }
        }


        void ReflectEntityComponentsRaw2(const entt::registry *registry, entt::entity entity,
                                         ComponentCallbackRaw on_component) {
            // Get the ID of entt::entity once
            const entt::id_type entity_type_id = entt::resolve<entt::entity>().id();

            for (auto [type_id, meta_type]: entt::resolve()) {
                // Debug::Log( "1 ReflectEntityComponentsRaw ReflectEntityComponents: " + std::to_string(static_cast<int>(type_id)), CREATE_CALLSTACK());

                auto *storage = registry->storage(type_id);

                // Corrected comparison: Use entt::resolve<entt::entity>().id()
                if (!storage || type_id == entity_type_id) {
                    // Corrected line
                    continue;
                }

                if (storage->contains(entity)) {
                    // const void* raw = storage->value(entity);
                    void *raw = const_cast<void *>(storage->value(entity));

                    // entt::meta_any instance = meta_type.from_void(raw);

                    if (on_component) {
                        on_component(entity, meta_type, raw);
                    }
                }
            }
        }

        // // 🔧 Обход всех компонентов всех сущностей
        // void ReflectComponents(entt::registry& registry, ComponentCallback on_component) {
        //     for (auto [type_id, meta_type] : entt::resolve()) {
        //         auto* storage = registry.storage(type_id);
        //         if (!storage) continue;
        //
        //         // Skip entt::entity itself if it somehow gets reflected as a component type,
        //         // as it's not a component in the traditional sense for serialization.
        //         if (type_id == entt::type_id<entt::entity>()) {
        //             continue;
        //         }
        //
        //         for (auto entity : *storage) {
        //             if (!storage->contains(entity)) continue;
        //
        //             void* raw = storage->value(entity);
        //             entt::meta_any instance = meta_type.from_void(raw);
        //
        //             if (on_component) {
        //                 on_component(entity, meta_type, instance);
        //             }
        //         }
        //     }
        // }
    }
}
