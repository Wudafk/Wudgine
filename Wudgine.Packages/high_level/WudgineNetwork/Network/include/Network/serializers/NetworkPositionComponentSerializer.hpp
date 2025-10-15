// network/serializers/NetworkPositionComponentSerializer.hpp
#pragma once

#include <memory>
#include <vector>
#include <typeindex>
#include <optional>
#include <cstring> // Для std::memcpy

#include "Gameplay/components/Position.hpp" // Убедитесь, что это правильный путь к PositionComponent

#include "Network/api/iNetworkComponentSerializer.hpp"
#include "Network/NetworkTypes.hpp"            // Для NetworkComponentData и NetworkComponentTypeRegistry
#include "Network/NetworkComponentTypeRegistry.hpp"
#include "Wudgine.Math/Math.hpp"

namespace Network {

/**
 * @brief Сериализатор для PositionComponent, соответствующий интерфейсу iNetworkComponentSerializer.
 */
class NetworkPositionComponentSerializer : public iNetworkComponentSerializer {
public:
    NetworkPositionComponentSerializer() = default;
    ~NetworkPositionComponentSerializer() override = default;

    /**
     * @brief Возвращает type_index компонента Core::PositionComponent.
     */
    std::type_index getComponentTypeIndex() const override {
        return std::type_index(typeid(Gameplay::Position));
    }

    /**
     * @brief Сериализует Core::PositionComponent из entt::registry в NetworkComponentData.
     * @param registry Реестр ECS.
     * @param entityId ID сущности.
     * @param typeRegistry Реестр типов компонентов (для получения ID компонента).
     * @return std::optional<NetworkComponentData> если компонент найден и сериализован, иначе std::nullopt.
     */
    std::optional<NetworkComponentData> serializeComponent(
        const entt::registry& registry,
        entt::entity entityId,
        const NetworkComponentTypeRegistry& typeRegistry) const override
    {
        // Проверяем, есть ли у сущности компонент PositionComponent
        if (registry.any_of<Gameplay::Position>(entityId)) {
            const auto& posComponent = registry.get<Gameplay::Position>(entityId);

            // Размер JPH::Vec3 всегда 3 float, поэтому буфер должен быть такого размера
            // Используем sizeof(JPH::Vec3) для большей надежности
            std::vector<std::byte> buffer(sizeof(Math::vec3));

            // --- ИСПРАВЛЕНИЕ ДЛЯ СЕРИАЛИЗАЦИИ ---
            // Копируем весь объект JPH::Vec3 как блок памяти

            auto vec = Math::vec3{ posComponent.x, posComponent.y, posComponent.z };
            std::memcpy(buffer.data(), &vec, sizeof(Math::vec3));
            // std::memcpy(buffer.data(), &posComponent.position, sizeof(JPH::Vec3));


            //std::vector<std::byte> buffer(sizeof(float) * 3); // x, y, z

            //std::memcpy(buffer.data(), posComponent.position.data(), sizeof(float) * 3);

            //std::memcpy(buffer.data(), &posComponent.position.GetX(), sizeof(float));
            //std::memcpy(buffer.data() + sizeof(float), &posComponent.position.GetY(), sizeof(float));
            //std::memcpy(buffer.data() + sizeof(float) * 2, &posComponent.position.GetZ(), sizeof(float));

            // Создаём NetworkComponentData
            NetworkComponentData data;
            data.componentId = typeRegistry.getComponentId<Gameplay::Position>(); // Получаем ID компонента из реестра
            data.data = buffer;
            //data.is_removed = false; // Этот флаг будет использоваться, когда компонент удаляется

            return data;
        }

        // Если компонент не найден у сущности
        return std::nullopt;
    }

    // --- Важно: Метод deserialize отсутствует в iNetworkComponentSerializer ---
    // Ваш интерфейс iNetworkComponentSerializer не включает метод deserialize.
    // Это означает, что десериализация, вероятно, происходит в другом месте,
    // возможно, в NetworkReceiveSystem, которая получает NetworkComponentData
    // и затем использует typeRegistry для определения типа компонента и его десериализации.
    // Если вам нужен метод deserialize в интерфейсе, его нужно будет добавить в iNetworkComponentSerializer.

    virtual void deserializeComponent(const NetworkComponentData& data, entt::registry& registry, entt::entity entityId) const override {
        // Убедитесь, что этот метод deserializeComponent добавлен в iNetworkComponentSerializer,
        // иначе он не будет частью интерфейса и не будет вызываться полиморфно.

        /*
        if (data.is_removed) {
            // Если флаг is_removed установлен, удаляем компонент с сущности
            if (registry.any_of<Gameplay::PositionComponent>(entityId)) {
                registry.remove<Gameplay::PositionComponent>(entityId);
            }
            return;
        }
        */

        // Получаем компонент PositionComponent для сущности.
        // Если компонента нет, он будет создан и добавлен к сущности.
        Gameplay::Position& posComponent = registry.get_or_emplace<Gameplay::Position>(entityId);

        // Проверяем, достаточно ли данных для десериализации 3 float
        if (data.data.size() < sizeof(float) * 3) {
            // throw std::runtime_error("NetworkPositionComponentSerializer: Недостаточно данных для десериализации Gameplay::PositionComponent.");
        }

        auto vec = Math::vec3{ 0,0,0 };
        std::memcpy(&vec, data.data.data(), sizeof(Math::vec3));
        posComponent.SetX(vec.x);
        posComponent.SetY(vec.y);
        posComponent.SetZ(vec.z);
    }
};

} // namespace Multiplayer