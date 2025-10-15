#version 450
#extension GL_ARB_separate_shader_objects : enable
#extension GL_ARB_shading_language_420pack : enable

// Входные данные из вершинного шейдера
layout(location = 0) in vec2 inTexCoord;

// Дескриптор, который содержит нашу UI-текстуру
// Binding 1 соответствует настройке в UpdateMaterialTexture
layout(binding = 1) uniform sampler2D textureSampler;

// Выходной цвет (пиксель на экране)
layout(location = 0) out vec4 outColor;

void main() {
    // Сэмплируем текстуру, используя входящие текстурные координаты
    outColor = texture(textureSampler, inTexCoord);

    // Примечание: Если цвета будут некорректными (например, синий и красный поменяются местами),
    // возможно, вам потребуется поменять местами компоненты цвета,
    // в зависимости от формата текстуры, например:
    // outColor = vec4(outColor.b, outColor.g, outColor.r, outColor.a);
}