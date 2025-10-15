#pragma once

#include <glm/glm.hpp>

#include "ECS/api/iComponent.hpp"

namespace ECS {
    struct Camera : iComponent<Camera, ID(ECS, Camera)> {
    public:
        // Correct data types for projection parameters
        float fieldOfView;
        float nearPlane;
        float farPlane;

        // Matrices to be calculated by a system
        glm::mat4 projection;
        glm::mat4 view;

        // Constructor to initialize all member variables
        Camera(float fieldOfView = glm::radians(45.0f),
               float nearPlane = 0.1f,
               float farPlane = 100.0f)
            : fieldOfView(fieldOfView),
              nearPlane(nearPlane),
              farPlane(farPlane),
              projection(1.0f), // Initialize to identity matrix
              view(1.0f) {}
    };
}