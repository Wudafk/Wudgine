namespace GameplayStateMachine {
    // Конкретное состояние для сущности "Attack"
    class AttackState : public State {
    public:
        void onEnter(entt::registry& registry, entt::entity entity) override {
            // Логика, которая выполняется при входе в состояние "Attack".
        }
    };
}