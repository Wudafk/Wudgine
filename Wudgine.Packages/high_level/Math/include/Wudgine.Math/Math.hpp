#pragma once

// Эта директива будет включать либо GLM, либо вашу собственную библиотеку.
#define USE_GLM_MATH

#ifdef USE_GLM_MATH
#include <glm/glm.hpp>
    #include <glm/gtc/matrix_transform.hpp>
    #include <glm/gtc/quaternion.hpp>
#else
// Если GLM не используется, здесь будут ваши собственные реализации
//#include "MyVector.hpp"
//#include "MyMatrix.hpp"
#endif

namespace Math {
#ifdef USE_GLM_MATH
    using vec2 = glm::vec2;
    using vec3 = glm::vec3;
    using vec4 = glm::vec4;
    using mat4 = glm::mat4;
    using quat = glm::quat;
    
    // Функции-обертки для GLM
    inline mat4 translate(const mat4& m, const vec3& v) {
        return glm::translate(m, v);
    }
    
    inline mat4 rotate(const mat4& m, float angle, const vec3& axis) {
        return glm::rotate(m, angle, axis);
    }
    
    inline mat4 scale(const mat4& m, const vec3& v) {
        return glm::scale(m, v);
    }
    
    inline mat4 perspective(float fov, float aspect, float near, float far) {
        return glm::perspective(fov, aspect, near, far);
    }

#else
    // Ваша собственная реализация
    using vec2 = MyVector2;
    using vec3 = MyVector3;
    using vec4 = MyVector4;
    using mat4 = MyMatrix4x4;
    using quat = MyQuaternion;

    // Ваши функции
    inline mat4 translate(const mat4& m, const vec3& v) {
        return m.Translate(v);
    }
    // ... и так далее для остальных функций
#endif
}