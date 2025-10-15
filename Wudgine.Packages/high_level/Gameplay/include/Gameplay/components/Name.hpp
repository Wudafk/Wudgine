#pragma once

#include "ECS/api/iComponent.hpp"

namespace Gameplay {
    using namespace ECS;

    struct Name : iComponent<Name, ID(Gameplay,Name)> {
    // struct Name : iComponent<Name, makeId("Gameplay,Name")> {
        std::string value;

        Name() : value("DefaultName") {
        }

        Name(std::string name) : value(name) {
        }
    };
}
