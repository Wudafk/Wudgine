#include "JsonSerialization/JsonSerializer.hpp"

#include <iostream>
#include <stdexcept>
#include <type_traits> // For std::is_base_of

#include "Utils/EntityUtils.hpp"
#include <Jolt/Math/Vec3.h>
#include <Jolt/Math/Quat.h>
#include <entt/entt.hpp>
#include <entt/meta/meta.hpp>
#include <entt/entity/registry.hpp>
#include <entt/entity/sparse_set.hpp>

#include "Debug/Debug.hpp"
#include "JsonSerialization/NlohmannJsonUtils.hpp"
#include "Gameplay/components/Position.hpp"


namespace JsonSerialization {
    // !!! CRITICAL: REMOVE THESE LINES !!!
    // These were for static members, but they are now non-static members of the class.
    // std::unordered_map<entt::id_type, EmplaceFunction> JsonSerializer::emplace_functions;
    // std::unordered_map<entt::id_type, SetFieldsFunction> JsonSerializer::set_fields_functions;


    // --- Non-static method implementations ---

    // No 'static' keyword here
    void JsonSerializer::register_component_emplace_func(entt::id_type type_id, EmplaceFunction func) {
        emplace_functions[type_id] = std::move(func);
    }

    // No 'static' keyword here
    void JsonSerializer::register_component_set_fields_func(entt::id_type type_id, SetFieldsFunction func) {
        set_fields_functions[type_id] = std::move(func);
    }


    // This can be a free function or a static member
    std::string trim_and_clean(const std::string& s) {
        if (s.empty()) {
            return s;
        }
        auto first = s.begin();
        while (first != s.end() && (std::isspace(static_cast<unsigned char>(*first)) || std::iscntrl(static_cast<unsigned char>(*first)))) {
            ++first;
        }
        auto last = s.end();
        while (last != first && (std::isspace(static_cast<unsigned char>(*(last - 1))) || std::iscntrl(static_cast<unsigned char>(*(last - 1))))) {
            --last;
        }
        return std::string(first, last);
    }


    nlohmann::json JsonSerializer::convert_meta_any_to_json(const entt::meta_any &p_meta_any) {
        if (!p_meta_any.type()) {
            return nlohmann::json();
        }

        auto type_id = p_meta_any.type().id();

        // Обработка базовых C++ типов
        if (type_id == entt::resolve<int>().id()) {
            return p_meta_any.cast<int>();
        } else if (type_id == entt::resolve<float>().id()) {
            return p_meta_any.cast<float>();
        } else if (type_id == entt::resolve<bool>().id()) {
            return p_meta_any.cast<bool>();
        } else if (type_id == entt::resolve<double>().id()) {
            return p_meta_any.cast<double>();
        } else if (type_id == entt::resolve<std::string>().id()) {
            return p_meta_any.cast<std::string>();
        } else if (type_id == entt::resolve<entt::entity>().id()) {
            entt::entity entity = p_meta_any.cast<entt::entity>();
            std::uint32_t simple_cast_id = static_cast<std::uint32_t>(entity);
            return simple_cast_id;

            // // 1. Преобразуем хэндл в целое число.
            // // 2. Используем маску, чтобы получить только ID, отбросив биты версии.
            // std::uint32_t entity_id = entt::to_integral(entity) & entt::entt_traits<entt::entity>::entity_mask;
            //
            // // Возвращаем ID в виде JSON-числа
            // return entity_id;
        }
        // Обработка Jolt Physics типов
        else if (type_id == entt::resolve<JPH::Vec3>().id()) {
            JPH::Vec3 jph_vec = p_meta_any.cast<JPH::Vec3>();
            return {{"x", jph_vec.GetX()}, {"y", jph_vec.GetY()}, {"z", jph_vec.GetZ()}};
        } else if (type_id == entt::resolve<JPH::Quat>().id()) {
            JPH::Quat jph_quat = p_meta_any.cast<JPH::Quat>();
            return {{"x", jph_quat.GetX()}, {"y", jph_quat.GetY()}, {"z", jph_quat.GetZ()}, {"w", jph_quat.GetW()}};
        }

        // Общая обработка пользовательских структур/компонентов с мета-зарегистрированными полями
        auto meta_type = entt::resolve(type_id);
        if (meta_type) {
            nlohmann::json component_json_obj = nlohmann::json::object();
            for (auto [id, data_member]: meta_type.data()) {
                entt::meta_any field_value = data_member.get(p_meta_any);
                if (field_value) {
                    // When serializing, we store field ID as a string key
                    component_json_obj[std::to_string(id)] = convert_meta_any_to_json(field_value);
                }
            }
            if (!component_json_obj.empty()) {
                return component_json_obj;
            }
        }

        std::cerr << "Warning: Unhandled meta_any type in convert_meta_any_to_json: "
                << p_meta_any.type().info().name().data() << std::endl;
        return nlohmann::json();
    }

    // No 'static' keyword here
    std::string JsonSerializer::serialize(const entt::registry &registry) {
        nlohmann::json world_json;
        nlohmann::json entities_json_array = nlohmann::json::array();

        registry.view<entt::entity>().each([&](const auto entity) {
            nlohmann::json entity_json;
            // --- СРАВНИВАЕМ ДВА СПОСОБА ПОЛУЧЕНИЯ ID ЗДЕСЬ ---
            auto entityId = EntityUtils::GetEntityId(entity);

            // Вы можете использовать любой из них, так как они должны быть одинаковыми
            entity_json["id"] = entityId;

            // entity_json["id"] = static_cast<int>(entity);
            DEBUG::Log("Entity: ");

            nlohmann::json components_json_array = nlohmann::json::array();

            NlohmannJsonUtils::ReflectEntityComponents(registry, entity,
                                    [&](entt::entity entity_param, const entt::meta_type &type,
                                        entt::meta_any &instance) {
                                        nlohmann::json component_json_obj;
                                        std::string component_name_correct(type.info().name().data(), type.info().name().size());
                                        component_json_obj["type"] = trim_and_clean(component_name_correct);

                                        std::cout << "Component: " << trim_and_clean(component_name_correct) << "\n";

                                        nlohmann::json fields_json_obj = nlohmann::json::object();

                                        NlohmannJsonUtils::ReflectComponentFields(entity_param, instance, type,
                                                               [&](entt::entity e, entt::id_type field_id,
                                                                   const entt::meta_data &field,
                                                                   const entt::meta_any value) {
                                                                   const auto &type_info = value.type().info();
                                                                   std::cout << "  Field: " << std::to_string(field_id) << " Type: " << type_info.name().data();

                                                                   if (type_info == entt::type_id<int>()) {
                                                                       std::cout << " Value (int): " << value.cast<int>() << "\n";
                                                                   } else if (type_info == entt::type_id<float>()) {
                                                                       std::cout << " Value (float): " << value.cast<float>() << "\n";
                                                                   } else if (type_info == entt::type_id<bool>()) {
                                                                       std::cout << " Value (bool): " << value.cast<bool>() << "\n";
                                                                   } else if (type_info == entt::type_id<double>()) {
                                                                       std::cout << " Value (double): " << value.cast<double>() << "\n";
                                                                   } else if (type_info == entt::type_id<std::string>()) {
                                                                       std::cout << " Value (string): '" << value.cast<std::string>() << "'\n";
                                                                   } else if (type_info == entt::type_id<JPH::Vec3>()) {
                                                                       JPH::Vec3 vec = value.cast<JPH::Vec3>();
                                                                       std::cout << " Value (JPH::Vec3): (" << vec.GetX() << ", " << vec.GetY() << ", " << vec.GetZ() << ")\n";
                                                                   } else if (type_info == entt::type_id<JPH::Quat>()) {
                                                                       JPH::Quat quat = value.cast<JPH::Quat>();
                                                                       std::cout << " Value (JPH::Quat): (" << quat.GetX() << ", " << quat.GetY() << ", " << quat.GetZ() << ", " << quat.GetW() << ", " << quat.GetW() << ")\n";
                                                                   } else {
                                                                       std::cout << " [Unrecognized type]\n";
                                                                   }

                                                                   if (value) {
                                                                       fields_json_obj[std::to_string(field_id)] =
                                                                               JsonSerializer::convert_meta_any_to_json(value);
                                                                   }
                                                               });

                                        component_json_obj["fields"] = fields_json_obj;
                                        components_json_array.push_back(component_json_obj);
                                    });

            entity_json["components"] = components_json_array;
            entities_json_array.push_back(entity_json);
        });

        world_json["entities"] = entities_json_array;
        return world_json.dump(4);
    }


    // --- Deserialize method (NO LONGER STATIC) ---
    void JsonSerializer::deserialize(const std::string& json_string, entt::registry& registry) { // <--- NO 'static' HERE
        registry.clear();

        nlohmann::json world_json = nlohmann::json::parse(json_string, nullptr, false);

        if (!world_json.contains("entities") || !world_json["entities"].is_array()) {
            std::cerr << "Error: JSON does not contain an 'entities' array." << std::endl;
            return;
        }

        for (const auto& entity_json : world_json["entities"]) {
            if (!entity_json.contains("id") || !entity_json["id"].is_number()) {
                std::cerr << "Warning: Entity JSON missing 'id' or 'id' is not a number. Skipping entity." << std::endl;
                continue;
            }
            entt::entity entity_id = static_cast<entt::entity>(entity_json["id"].get<int>());

            entt::entity entity = registry.create(entity_id);
            if (entity != entity_id) {
                std::cerr << "Warning: Created entity ID " << static_cast<int>(entity)
                          << " does not match deserialized ID " << static_cast<int>(entity_id)
                          << ". This might lead to unexpected behavior if IDs are important. "
                          << "Consider ensuring registry is completely clear or managing IDs carefully." << std::endl;
            }
            std::cout << "Deserializing Entity: " << static_cast<int>(entity) << "\n";


            if (entity_json.contains("components") && entity_json["components"].is_array()) {
                for (const auto& component_json : entity_json["components"]) {
                    if (!component_json.contains("type") || !component_json["type"].is_string()) {
                        std::cerr << "Warning: Component JSON missing 'type' or 'type' is not a string. Skipping component." << std::endl;
                        continue;
                    }
                    std::string component_type_name = component_json["type"].get<std::string>();
                    component_type_name = trim_and_clean(component_type_name);

                    entt::id_type component_type_id = entt::hashed_string(component_type_name.c_str());
                    entt::meta_type component_meta_type = entt::resolve(component_type_id);
                    if (!component_meta_type) {
                        std::cerr << "Warning: Could not resolve meta type for component '" << component_type_name
                                  << "'. Ensure it's registered. Skipping component for entity " << static_cast<int>(entity) << "." << std::endl;
                        continue;
                    }

                    // These now correctly access the non-static member 'emplace_functions'
                    // because deserialize is now a non-static method.
                    auto it = emplace_functions.find(component_meta_type.id());
                    if (it == emplace_functions.end()) {
                        std::cerr << "Warning: No emplace function registered for component type '" << component_type_name
                                  << "'. Ensure it's registered with register_component_emplace_func. Skipping component for entity " << static_cast<int>(entity) << "." << std::endl;
                        continue;
                    }

                    // Core::iComponent& created_component_ref = it->second(registry, entity);
                    it->second(registry, entity);
                    // if (!temp_meta_instance) { // temp_meta_instance is no longer used directly here
                    //     std::cerr << "Warning: Emplace function for component type '" << component_type_name
                    //              << "' failed to create an instance. Skipping component for entity " << static_cast<int>(entity) << "." << std::endl;
                    //     continue;
                    // }

                    // These now correctly access the non-static member 'set_fields_functions'
                    auto set_fields_it = set_fields_functions.find(component_type_id);
                    if (set_fields_it == set_fields_functions.end()) {
                        std::cerr << "Warning: No set fields function registered for component type '" << component_type_name
                                  << "'. Skipping field assignment for entity " << static_cast<int>(entity) << "." << std::endl;
                        continue;
                    }

                    if (component_json.contains("fields") && component_json["fields"].is_object()) {
                        set_fields_it->second(registry, entity, component_json["fields"]);
                    }
                }
            }
        }
    }

    // --- Static helper methods ---
    entt::meta_any JsonSerializer::convert_json_to_meta_any(const nlohmann::json& json_value, entt::meta_type target_type) {
        if (!target_type) {
            return {};
        }

        entt::id_type type_id = target_type.id();

        if (type_id == entt::resolve<int>().id()) {
            if (json_value.is_number_integer()) return entt::meta_any{json_value.get<int>()};
            if (json_value.is_number()) return entt::meta_any{static_cast<int>(json_value.get<double>())};
        } else if (type_id == entt::resolve<float>().id()) {
            if (json_value.is_number()) {
                return entt::meta_any{static_cast<float>(json_value.get<double>())};
            }
        } else if (type_id == entt::resolve<bool>().id()) {
            if (json_value.is_boolean()) return entt::meta_any{json_value.get<bool>()};
        } else if (type_id == entt::resolve<double>().id()) {
            if (json_value.is_number()) return entt::meta_any{json_value.get<double>()};
        } else if (type_id == entt::resolve<std::string>().id()) {
            if (json_value.is_string()) return entt::meta_any{json_value.get<std::string>()};
        } else if (type_id == entt::resolve<entt::entity>().id()) {
            if (json_value.is_number_integer()) return entt::meta_any{entt::entity(json_value.get<int>())};
        }


        else if (type_id == entt::resolve<JPH::Vec3>().id()) {
            if (json_value.is_object() && json_value.contains("x") && json_value.contains("y") && json_value.contains("z")) {
                return entt::meta_any{JPH::Vec3(json_value["x"].get<float>(), json_value["y"].get<float>(), json_value["z"].get<float>())};
            }
        } else if (type_id == entt::resolve<JPH::Quat>().id()) {
            if (json_value.is_object() && json_value.contains("x") && json_value.contains("y") && json_value.contains("z") && json_value.contains("w")) {
                return entt::meta_any{JPH::Quat(json_value["x"].get<float>(), json_value["y"].get<float>(), json_value["z"].get<float>(), json_value["w"].get<float>())};
            }
        } else {
            // Placeholder for nested struct deserialization if needed.
            // This is more complex and depends on how you meta-register nested structs.
            std::cerr << "Warning: Unsupported target type for direct JSON to meta_any conversion: "
                      << target_type.info().name().data() << std::endl;
        }

        return {};
    }



        // template<typename Component, typename... Args>
        // static void _base_componentSetFields(entt::registry &registry, entt::entity entity,
        //                                      const nlohmann::json &fields_json) {
        //     Component &comp = registry.get<Component>(entity);
        //     entt::meta_type component_meta_type = entt::resolve<Component>();
        //
        //     for (auto &field_item: fields_json.items()) {
        //         entt::id_type field_id = static_cast<entt::id_type>(std::stoul(field_item.key()));
        //         const nlohmann::json &field_value_json = field_item.value();
        //
        //         entt::meta_data meta_data_member = component_meta_type.data(field_id);
        //         if (!meta_data_member) {
        //             std::cerr << "Warning: No meta data member for field ID '" << field_item.key() <<
        //                     "' in PositionComponent. Skipping." << std::endl;
        //             continue;
        //         }
        //
        //         entt::meta_type target_field_type = meta_data_member.type();
        //         entt::meta_any deserialized_value = JsonSerialization::JsonSerializer::convert_json_to_meta_any(
        //             field_value_json, target_field_type);
        //
        //         if (deserialized_value) {
        //             // *** КЛЮЧЕВОЙ МОМЕНТ: Используем meta_data_member.set() с ПРЯМОЙ ССЫЛКОЙ (`comp`) ***
        //             if (!meta_data_member.set(comp, deserialized_value)) {
        //                 std::cerr << "Warning: Failed to set field ID '" << field_item.key() <<
        //                         "' for PositionComponent. Type mismatch or other issue." << std::endl;
        //             } else {
        //                 std::cout << "    PositionComponent field set: " << field_item.key() << std::endl;
        //                 // Проверка:
        //                 entt::meta_any check_value = meta_data_member.get(comp);
        //                 if (check_value) {
        //                     if (check_value.type() == entt::resolve<float>()) {
        //                         std::cout << "      VERIFY: PositionComponent field " << field_item.key() <<
        //                                 " value AFTER set and GET: " << check_value.cast<float>() << "\n";
        //                     }
        //                     // Добавьте проверки для других типов (JPH::Vec3)
        //                 }
        //             }
        //         } else {
        //             std::cerr << "Warning: Failed to convert JSON value for field ID '" << field_item.key()
        //                     << "' to target type " << target_field_type.info().name().data()
        //                     << ". Skipping field for PositionComponent." << std::endl;
        //         }
        //     }
        // }


} // namespace JsonSerialization