#pragma once //TODO: может быть убрать намеренно, чтобы ядро использовалось только в одном месте.

#include "Library/EngineStages.hpp"
#include "StageRegistrar.hpp"

namespace Wudgine {
    void Initialize() {
        RunStage(Wudgine::Stages::Register);
        RunStage(Wudgine::Stages::Initialization);
    }
}
