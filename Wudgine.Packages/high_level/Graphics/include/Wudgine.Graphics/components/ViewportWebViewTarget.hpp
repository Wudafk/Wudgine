#pragma once

#include "ECS/Entity/Entity.hpp"
#include "ECS/api/iComponent.hpp"

namespace Wudgine::Graphics {
    // struct ViewportCameraTarget : ECS::iComponent<ViewportCameraTarget, ID(Wudgine::Graphics, ViewportCameraTarget)> {
    struct ViewportWebViewTarget {
        ECS::Entity targetEntity; // ID сущности, на которой висит компонент Camera

        ViewportWebViewTarget(ECS::Entity p_targetEntity) : targetEntity(p_targetEntity) {
        }
    };
}
