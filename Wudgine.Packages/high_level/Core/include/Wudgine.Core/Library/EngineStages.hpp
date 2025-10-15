// #pragma once
//
// namespace Wudgine {
//     enum class EngineStages {
//         // PreRegistry,     // For registering handlers and factories
//         // ComponentRegistry, // For registering components and metadata
//         // PostRegistry     // For final setup that depends on registered components
//
//         RegisteringComponentRegistrationHandlers, // Stage 1: Register all handler functions
//         ComponentRegistration,                    // Stage 2: Register all components
//         // Add more stages as needed...
//     };
// }

#pragma once
#include "../StageRegistrar.hpp"

namespace Wudgine::Stages {
    // The top-level engine stages
    const inline StageName Register = "Engine::Register";
    const inline StageName Initialization = "Engine::Initialization";
}