#pragma once

#include "../../../../ECS/include/ECS/World/World.hpp"
#include "ECS/components/Parent.hpp"
#include "Gameplay/components/Name.hpp"
#include "Gameplay/components/Position.hpp"
#include "JsonSerialization/JsonSerializer.hpp"

namespace JsonSerialization {
    [[maybe_unused]]
    static void InitializeAllComponentMeta(ECS::WorldFactory &factory, ECS::World& world) {
        auto jsonSerializerPtr = std::make_unique<JsonSerializer>();

        jsonSerializerPtr->RegisterComponent<Gameplay::Position>();
        jsonSerializerPtr->RegisterComponent<Gameplay::Name>();
        jsonSerializerPtr->RegisterComponent<Parent>();

        world.getContainer()->Register<JsonSerializer>(std::move(jsonSerializerPtr));
    }
}
