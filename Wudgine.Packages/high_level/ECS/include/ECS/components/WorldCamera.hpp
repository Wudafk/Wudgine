#pragma once

#include "Camera.hpp"
#include "ECS/api/iComponent.hpp"

namespace ECS {
    struct WorldCamera : iComponent<WorldCamera, ID(ECS,WorldCamera)> {
        int qwe;//TODO: это поле нужно временно
        //TODO: поле надо будет удалить
        //TODO: это должен быть пустой компонент тэг, но его нельзя передавать в With в entt
        //TODO: поэтому надо будет использовать его только как тэг в Any или в Tag определении фильтра

        WorldCamera() {
        }
    };
}
