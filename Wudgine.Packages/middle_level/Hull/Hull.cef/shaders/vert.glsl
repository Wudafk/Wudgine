#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(binding = 0) uniform UniformBufferObject {
    mat4 model;
    mat4 view;
    mat4 proj;
    vec4 color; // <-- Добавлено
} ubo;

layout(location = 0) in vec3 in_position;
layout(location = 1) in vec3 in_color;
layout(location = 2) in vec3 in_normal;
//layout(location = 3) in vec2 inTexCoord;

layout(location = 0) out vec3 out_color;
layout(location = 1) out vec3 out_normal; // Передаем нормаль во фрагментный шейдер

void main() {
    out_color = in_color;
    out_normal = in_normal; // Передаем нормаль без преобразований
    gl_Position = ubo.proj * ubo.view * ubo.model * vec4(in_position, 1.0);
}