#version 450
#extension GL_ARB_separate_shader_objects : enable
#extension GL_ARB_shading_language_420pack : enable

// Входные атрибуты вершин (соответствуют UIVertex в C++)
layout(location = 0) in vec3 inPos;
layout(location = 1) in vec2 inTexCoord;

// Выходные данные для фрагментного шейдера
layout(location = 0) out vec2 outTexCoord;

void main() {
    gl_Position = vec4(inPos, 1.0);
    outTexCoord = inTexCoord;
}