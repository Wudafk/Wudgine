// wgecs/network/src/ECS/iNetworkComponentSerializer.hpp
#pragma once

#include <vector>
#include <memory>    // Для std::unique_ptr
#include <typeindex> // Для std::type_index
#include <optional> // For std::optional

#include <entt/entt.hpp>

#include "Network/NetworkTypes.hpp" // Для NetworkComponentData
#include "Network/NetworkComponentTypeRegistry.hpp"

namespace Network {

    // Абстрактный базовый класс для сериализатора компонента.
    // Core будет работать с указателями на этот интерфейс.
    class iNetworkComponentSerializer {
    public:
        virtual ~iNetworkComponentSerializer() = 0;

        // Возвращает type_index компонента, который этот сериализатор обрабатывает.
        virtual std::type_index getComponentTypeIndex() const = 0;

        /**
         * @brief Сериализует компонент, если сущность его имеет.
         * @param registry Реестр ECS.
         * @param entityId ID сущности.
         * @param typeRegistry ССЫЛКА НА РЕЕСТР ТИПОВ КОМПОНЕНТОВ (ТОЛЬКО ДЛЯ ЧТЕНИЯ).
         * @return std::optional<NetworkComponentData> если компонент найден и сериализован, иначе std::nullopt.
         */
        virtual std::optional<NetworkComponentData> serializeComponent(
            const entt::registry& registry,
            entt::entity entityId,
            const NetworkComponentTypeRegistry& typeRegistry) const = 0; // <<< ADD 'const' HERE

        virtual void deserializeComponent(
            const NetworkComponentData& data,
            entt::registry& registry,
            entt::entity entityId) const = 0;

    };

} // namespace Core