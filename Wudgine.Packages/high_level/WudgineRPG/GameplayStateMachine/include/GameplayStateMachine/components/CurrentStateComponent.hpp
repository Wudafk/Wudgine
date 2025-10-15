#include "../base/BaseState.hpp"

namespace GameplayStateMachine {
    struct CurrentStateComponent {
        BaseState state = BaseState::Idle;
    };
}