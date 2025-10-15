#include <memory>
#include <map>
#include <string>

namespace StateMachine {
    // Шаблонный класс для стейт-машины.
    template<typename StateID>
    class StateMachine {
    private:
        std::map<StateID, std::unique_ptr<State> > states;
        entt::registry &registry;

    public:
        StateMachine(entt::registry &p_registry) : registry(p_registry) {
        }

        // Добавление нового состояния.
        void addState(StateID id, std::unique_ptr<State> state) {
            states[id] = std::move(state);
        }

        // Метод для смены состояния сущности.
        void changeState(entt::entity entity, StateID new_state_id) {
            auto &state_component = registry.get_or_emplace<StateComponent>(entity);

            // 1. Выход из текущего состояния
            if (state_component.current_state) {
                state_component.current_state->onExit(registry, entity);
            }

            // 2. Вход в новое состояние
            if (states.count(new_state_id)) {
                state_component.current_state = states[new_state_id].get();
                state_component.current_state->onEnter(registry, entity);
            }
        }
    };
}
