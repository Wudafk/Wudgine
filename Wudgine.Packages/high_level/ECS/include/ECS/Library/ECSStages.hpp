#pragma once

#include "Wudgine.Core/StageRegistrar.hpp"

namespace Wudgine::Stages {
    // The top-level engine stages
    const inline StageName RegisteringComponentRegistrationHandlers = "ECS::RegisteringComponentRegistrationHandlers";
    const inline StageName ComponentRegistration = "ECS::ComponentRegistration";
}
