// Resources/ResourceManager.hpp
#pragma once

#include <string>
#include <filesystem>

namespace Resources {
    class ResourceManager {
    public:
        enum class AppMode {
            Editor,
            Standalone
        };

    private:
        std::string _base_path;
        AppMode _mode;

    public:
        void initialize(AppMode p_mode, const std::string &p_base_path) {
            _mode = p_mode;
            _base_path = p_base_path;
        }

        std::string get_full_path(const std::string &p_relative_path) {
            // Объединяем базовый путь и относительный
            std::filesystem::path full_path = std::filesystem::path(_base_path) / p_relative_path;
            return full_path.string();
        }
    };

    // ... в вашей ECS-системе
    void create_jolt_body_from_ecs(entt::entity p_entity, const ResourceManager &p_resource_manager) {
        const auto &collider_comp = registry.get<JoltColliderComponent>(p_entity);
        std::string full_path = p_resource_manager.get_full_path(collider_comp.collider_file_path);

        // Здесь вы вызываете вашу функцию загрузки, например
        // load_jolt_mesh_collider_data(full_path, ...);
    }
}
