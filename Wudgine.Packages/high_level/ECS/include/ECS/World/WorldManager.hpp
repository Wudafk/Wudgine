#pragma once

#include <memory>
#include <vector>
#include <unordered_map>
#include "World.hpp"

namespace ECS {

// Используем using для удобства, если ID мира - это, например, uint32_t
using WorldId = uint32_t;

// Use an enum class for compile-time safety for invalid IDs
enum class WorldInvalidId : WorldId {
    INVALID_WORLD_ID = 0 // Or some other value that can't be a real ID
};

// You can then use it like:
// Core::WorldId mainGameWorldId = static_cast<Core::WorldId>(Core::WorldInvalidId::INVALID_WORLD_ID);
// This is explicit and clear.

// Alternatively, for convenience, you can have a helper constant
// to avoid the static_cast every time:
const WorldId INVALID_WORLD_ID = static_cast<WorldId>(WorldInvalidId::INVALID_WORLD_ID);


class WorldManager {

public:
    static const int DEFAULT_WORLD_ID = 0; // Пример ID для мира по умолчанию. Вы можете выбрать любой.

    WorldManager();
    ~WorldManager();

    // Создает новый игровой мир и возвращает его ID
    WorldId createWorld();

    /**
         * @brief Adds an already-created CoreECSWorld to the manager's collection.
         * The manager takes ownership of the world.
         * @param world A unique_ptr to the CoreECSWorld to manage.
         * @return The ID assigned to the managed world, or INVALID_WORLD_ID if the world is null.
         */
    WorldId addManagedWorld(std::unique_ptr<World> world);

    // Удаляет мир по ID
    void destroyWorld(WorldId id);

    // Получить указатель на мир по ID (осторожно с владением!)
    std::shared_ptr<World> getWorld(WorldId id);

private:
    std::unordered_map<WorldId, std::shared_ptr<World>> worlds;
    WorldId nextWorldId = 1; // Простой счетчик для генерации уникальных ID
};

} // namespace ECS