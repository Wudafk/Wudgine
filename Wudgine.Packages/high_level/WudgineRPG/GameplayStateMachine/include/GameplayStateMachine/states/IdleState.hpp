namespace GameplayStateMachine {
    // Конкретное состояние для сущности "Idle"
    class IdleState : public State {
    public:
        void onEnter(entt::registry& registry, entt::entity entity) override {
            // Логика, которая выполняется при входе в состояние "Idle".
            // Например, проиграть анимацию бездействия.
        }

        void update(entt::registry& registry, entt::entity entity, float dt) override {
            // Логика, которая выполняется каждый кадр в состоянии "Idle".
            // Например, проверить, находится ли враг в зоне видимости.
        }
    };
}