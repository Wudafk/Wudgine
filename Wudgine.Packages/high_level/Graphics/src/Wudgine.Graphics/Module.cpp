#include "Wudgine.Graphics/Module.hpp"

#include "Wudgine.Graphics/systemGroups/RenderSystemGroup.hpp"
#include "Wudgine.Graphics/systemGroups/BeginRenderSystemGroup.hpp"
#include "Wudgine.Graphics/systemGroups/DrawRenderSystemGroup.hpp"
#include "Wudgine.Graphics/systemGroups/EndRenderSystemGroup.hpp"
#include "Wudgine.Graphics/systems/BeginRenderSystem.hpp"
#include "Wudgine.Graphics/systems/CameraSystem.hpp"
#include "Wudgine.Graphics/systems/CircularMotionSystem.hpp"
#include "Wudgine.Graphics/systems/EndRenderSystem.hpp"
#include "Wudgine.Graphics/systems/RenderSystem.hpp"
#include "Wudgine.Graphics/systems/PresentSystem.hpp"
#include "Wudgine.Graphics/systems/SpinSystem.hpp"
#include "Wudgine.Graphics/systems/UIRenderSystem.hpp"
#include "Wudgine.Graphics/systems/WorldToScreenSystem.hpp"

namespace Wudgine::Graphics {
    class PresentSystem;

    void AddModule(ECS::SystemManager &systemManager) {
        systemManager.RegisterSystem<RenderSystemGroup>();
        systemManager.RegisterSystem<BeginRenderSystemGroup>();
        systemManager.RegisterSystem<DrawRenderSystemGroup>();
        systemManager.RegisterSystem<EndRenderSystemGroup>();

        systemManager.RegisterSystem<BeginRenderSystem>();
        systemManager.RegisterSystem<EndRenderSystem>();

        // systemManager.RegisterSystem<CameraSystem>();
        // systemManager.RegisterSystem<SpinSystem>();
        // systemManager.RegisterSystem<CircularMotionSystem>();
        systemManager.RegisterSystem<RenderSystem>();
        systemManager.RegisterSystem<PresentSystem>();

        systemManager.RegisterSystem<UIRenderSystem>();
        systemManager.RegisterSystem<WorldToScreenSystem>();
    }
}
