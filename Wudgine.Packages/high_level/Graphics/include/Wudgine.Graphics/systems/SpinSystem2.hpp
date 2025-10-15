#pragma once

#include "ECS/api/iSystem.hpp"
#include "ECS/System/SystemState.hpp"
#include "Wudgine.Render/iRenderer.hpp"
#include "Wudgine.Render/Renderable.hpp" // Включаем нашу новую структуру
#include "Wudgine.RenderGraph/iRenderGraph.hpp" // Включаем нашу новую структуру
#include <vector>

#include "RenderSystem.hpp"
#include "/Gameplay/components/Position.hpp"
#include "Gameplay/components/Rotation.hpp"
#include "Wudgine.Graphics/systemGroups/DrawRenderSystemGroup.hpp"
#include "ECS/System/iSystem.hpp"
#include "Wudgine.Graphics/components/AngularVelocity.hpp"
#include "Wudgine.Graphics/components/CircularMotion.hpp"

using namespace Gameplay;

class SpinSystem : public iSystem<
            Sorting<
                UpdateInGroup<DrawRenderSystemGroup>, UpdateAfter<RenderSystem>
            >,
            Filter<
                With<AngularVelocity, Rotation>
            >,
            Fps<30>
        > {
public:
    void Update(double deltaTime, const SystemState &systemState, Entity entity,
                const AngularVelocity &angularVelocity, Rotation &rotation) {
        // Преобразуем угловую скорость в кватернион
        Math::quat deltaRotation = Math::quat(angularVelocity.value * static_cast<float>(deltaTime));

        // Применяем вращение к существующему кватерниону
        // Порядок умножения важен: новая_ротация = старая_ротация * дельта_ротация
        rotation.value = rotation.value * deltaRotation;

        // Нормализуем кватернион, чтобы избежать накопления ошибок
        rotation.value = glm::normalize(rotation.value);
    }
};

class SpinSystem extends iSystem(
                    Sorting(
                        UpdateInGroup(DrawRenderSystemGroup), UpdateAfter(RenderSystem)
                    ),
                    Filter(
                        With(AngularVelocity, Rotation)
                    ),
                    Fps(30)
        ) {
    override Update(deltaTime: double, systemState: SystemState, entity: Entity,
                angularVelocity: AngularVelocity, rotation: Rotation): void {
        // Преобразуем угловую скорость (в радианах/сек) в кватернион
        // gl-matrix использует Vec3 для угловой скорости
        // Имена функций в gl-matrix отличаются: quat.setAxisAngle
        const deltaRotation: glm.quat = glm.quat.create();
        const axis: glm.vec3 = glm.vec3.create();

        // Ось вращения - это нормализованный вектор угловой скорости
        glm.vec3.normalize(axis, angularVelocity.value);
        // Угол вращения = величина угловой скорости * дельта времени
        const angle = glm.vec3.length(angularVelocity.value) * deltaTime;

        glm.quat.setAxisAngle(deltaRotation, axis, angle);

        // Применяем вращение к существующему кватерниону
        // Порядок умножения важен: новая_ротация = старая_ротация * дельта_ротация
        glm.quat.multiply(rotation.value, rotation.value, deltaRotation);

        // Нормализуем кватернион, чтобы избежать накопления ошибок
        // gl-matrix автоматически нормализует кватернионы после некоторых операций,
        // но явная нормализация - хорошая практика
        glm.quat.normalize(rotation.value, rotation.value);
    }
};
