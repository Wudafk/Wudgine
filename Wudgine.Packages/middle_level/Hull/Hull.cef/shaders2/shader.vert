#version 450

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inColor;
layout(location = 2) in vec3 inNormal;
layout(location = 3) in vec2 inTexCoord;
// ...

// ✅ REPLACE THIS with a uniform buffer
// layout(push_constant) uniform Push {
//     mat4 modelMatrix;
// } push;

// ✅ USE THIS instead
layout(set = 0, binding = 0) uniform UniformBufferObject {
    mat4 model;
} ubo;

layout(location = 0) out vec3 fragColor;

void main() {
    gl_Position = ubo.model * vec4(inPosition, 1.0);
    fragColor = inColor;
}