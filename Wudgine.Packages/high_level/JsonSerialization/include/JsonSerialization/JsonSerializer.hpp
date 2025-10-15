#pragma once

#include <string>
#include <vector>
#include <functional>
#include <unordered_map>
#include <iostream>
#include <stdexcept>
#include <Jolt/Jolt.h>

#include <entt/entt.hpp>
#include <entt/meta/meta.hpp>
#include <entt/core/type_info.hpp> // Обеспечивает entt::type_info::id_type

#include <nlohmann/json.hpp>

#pragma once

namespace JsonSerialization {
    using EmplaceFunction = std::function<void(entt::registry &, entt::entity)>;
    using SetFieldsFunction = std::function<void(entt::registry &, entt::entity, const nlohmann::json &)>;

    class JsonSerializer {
    public:
        JsonSerializer() = default; // Теперь это обычный конструктор

        // serialize и deserialize теперь методы экземпляра
        std::string serialize(const entt::registry &registry);

        void deserialize(const std::string &json_string, entt::registry &registry);

        // deserialize может остаться статическим, если ему не нужно состояние экземпляра

        // register_component_emplace_func и register_component_set_fields_func
        // теперь методы экземпляра, работающие с НЕстатическими картами
        void register_component_emplace_func(entt::id_type type_id, EmplaceFunction func);

        void register_component_set_fields_func(entt::id_type type_id, SetFieldsFunction func);

        template<typename Component>
        void RegisterComponent() {
            entt::id_type typeId = entt::resolve<Component>().id();
            emplace_functions[typeId] = static_cast<EmplaceFunction>(
                [](entt::registry &registry, entt::entity entity) -> void {
                    registry.emplace<Component>(entity);
                }
            );
            set_fields_functions[typeId] = static_cast<SetFieldsFunction>(
                [](entt::registry &registry, entt::entity entity,
                   const nlohmann::json &fields_json) {
                    JsonSerializer::_base_componentSetFields<Component>(registry, entity, fields_json);
                }
            );
        }

        static entt::meta_any convert_json_to_meta_any(const nlohmann::json &json_value, entt::meta_type target_type);

        void Refle_base_ctAllEntities(entt::registry &registry);

    private:
        // Теперь это члены экземпляра
        std::unordered_map<entt::id_type, EmplaceFunction> emplace_functions;
        std::unordered_map<entt::id_type, SetFieldsFunction> set_fields_functions;

        // Эти helper-функции могут остаться статическими, если они не зависят от состояния экземпляра
        static nlohmann::json convert_meta_any_to_json(const entt::meta_any &p_meta_any);

        template<typename Component, typename... Args>
        static void _base_componentSetFields(entt::registry &registry, entt::entity entity,
                                                     const nlohmann::json &fields_json) {
            Component &comp = registry.get<Component>(entity);
            entt::meta_type component_meta_type = entt::resolve<Component>();

            for (auto &field_item: fields_json.items()) {
                entt::id_type field_id = static_cast<entt::id_type>(std::stoul(field_item.key()));
                const nlohmann::json &field_value_json = field_item.value();

                entt::meta_data meta_data_member = component_meta_type.data(field_id);
                if (!meta_data_member) {
                    std::cerr << "Warning: No meta data member for field ID '" << field_item.key() <<
                            "' in component " << component_meta_type.info().name().data() << ". Skipping." << std::endl;
                    continue;
                }

                entt::meta_type target_field_type = meta_data_member.type();
                entt::meta_any deserialized_value = JsonSerializer::convert_json_to_meta_any(
                    field_value_json, target_field_type);

                if (deserialized_value) {
                    if (!meta_data_member.set(comp, deserialized_value)) {
                        std::cerr << "Warning: Failed to set field ID '" << field_item.key() <<
                                "' for component " << component_meta_type.info().name().data() << ". Type mismatch or other issue." << std::endl;
                    } else {
                        std::cout << "    Component field set: " << field_item.key() << std::endl;
                        entt::meta_any check_value = meta_data_member.get(comp);
                        if (check_value) {
                            if (check_value.type() == entt::resolve<float>()) {
                                std::cout << "      VERIFY: Field " << field_item.key() <<
                                        " value AFTER set and GET: " << check_value.cast<float>() << "\n";
                            } else if (check_value.type() == entt::resolve<int>()) {
                                 std::cout << "      VERIFY: Field " << field_item.key() <<
                                        " value AFTER set and GET: " << check_value.cast<int>() << "\n";
                            } else if (check_value.type() == entt::resolve<JPH::Vec3>()) {
                                 JPH::Vec3 vec = check_value.cast<JPH::Vec3>();
                                 std::cout << "      VERIFY: Field " << field_item.key() <<
                                        " value AFTER set and GET: (" << vec.GetX() << ", " << vec.GetY() << ", " << vec.GetZ() << ")\n";
                            }
                        }
                    }
                } else {
                    std::cerr << "Warning: Failed to convert JSON value for field ID '" << field_item.key()
                            << "' to target type " << target_field_type.info().name().data()
                            << ". Skipping field for component " << component_meta_type.info().name().data() << "." << std::endl;
                }
            }
        }
    };
}
