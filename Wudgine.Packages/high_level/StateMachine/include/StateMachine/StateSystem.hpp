namespace StateMachine {
    void StateSystem(entt::registry& registry, float dt) {
        auto view = registry.view<StateComponent>();
        for (auto [entity, state] : view.each()) {
            if (state.current_state) {
                state.current_state->update(registry, entity, dt);
            }
        }
    }
}