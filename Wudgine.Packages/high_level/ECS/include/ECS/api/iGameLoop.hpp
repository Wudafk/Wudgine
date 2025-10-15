#pragma once // Гарантирует, что файл включается только один раз

namespace ECS {
    // class iCoreWorld;

    class iGameLoop {
    public:
        virtual ~iGameLoop() = default;
    };
} // namespace ECS
