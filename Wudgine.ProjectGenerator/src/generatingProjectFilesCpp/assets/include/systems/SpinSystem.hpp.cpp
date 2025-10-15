#include <map>
#include <string>

const std::map<std::string, std::string> SpinSystem_hpp = {
    {
        "projectRelativeDirPath", "assets/include/systems/SpinSystem.hpp"
    },
    {
        "content", R"raw(
#pragma once

#include "ECS/System/iSystem.hpp"
#include "ECS/System/SystemState.hpp"
#include "Wudgine.Render/iRenderer.hpp"
#include "Wudgine.Render/Renderable.hpp" // Включаем нашу новую структуру
#include "Wudgine.RenderGraph/iRenderGraph.hpp" // Включаем нашу новую структуру
#include <vector>

#include "Wudgine.Graphics/systems/RenderSystem.hpp"
#include "Gameplay/components/Position.hpp"
#include "Gameplay/components/Rotation.hpp"
#include "Wudgine.Graphics/systemGroups/DrawRenderSystemGroup.hpp"
#include "ECS/System/iSystem.hpp"
#include "Wudgine.Graphics/components/AngularVelocity.hpp"
#include "Wudgine.Graphics/components/CircularMotion.hpp"


//tODO: сделать чтобы FilterQuery был необязательным и остальные тоже.
namespace Wudgine::Graphics {
    class SpinSystem : public iSystem<
                Sorting<UpdateInGroup<DrawRenderSystemGroup>, UpdateAfter<RenderSystem>>,
                Fps<30>,
                Filter<
                    With<Gameplay::AngularVelocity, Gameplay::Rotation>
                >
            > {
    public:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<Wudgine::Graphics::DrawRenderSystemGroup>, UpdateBefore<RenderSystem>)

        SpinSystem() {
        }

        void Update(double deltaTime, const SystemState &systemState, Entity entity,
                    const Gameplay::AngularVelocity &angularVelocity, Gameplay::Rotation &rotation) {
            // Преобразуем угловую скорость в кватернион
            Math::quat deltaRotation = Math::quat(angularVelocity.value * static_cast<float>(deltaTime));

            // Применяем вращение к существующему кватерниону
            // Порядок умножения важен: новая_ротация = старая_ротация * дельта_ротация
            rotation.value = rotation.value * deltaRotation;

            // Нормализуем кватернион, чтобы избежать накопления ошибок
            rotation.value = glm::normalize(rotation.value);
        }

    private:
    };
}

// CONSTRUCTOR_ARGS(Wudgine::Graphics::RenderSystem, Wudgine::Render::iRenderer, Wudgine::RenderGraph::iRenderGraph);

)raw"
    }
};
