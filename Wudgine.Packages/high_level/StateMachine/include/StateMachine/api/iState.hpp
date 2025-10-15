#include <entt/entt.hpp>

namespace StateMachine {
    // Базовый класс для всех состояний.
    // Каждый конкретный State должен от него наследоваться.
    class State {
    public:
        virtual ~State() = default;

        virtual void onEnter(entt::registry &registry, entt::entity entity) {
        }

        virtual void onExit(entt::registry &registry, entt::entity entity) {
        }

        virtual void update(entt::registry &registry, entt::entity entity, float dt) {
        }
    };

    // Компонент, который каждая сущность будет иметь, чтобы быть частью стейт-машины.
    struct StateComponent {
        State *current_state = nullptr;
    };
}
