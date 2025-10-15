#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) in vec3 out_color;
layout(location = 1) in vec3 out_normal;

layout(location = 0) out vec4 out_fragment_color;

void main() {
    // Упрощенный расчет освещения
    vec3 normal = normalize(out_normal);
    vec3 lightDirection = normalize(vec3(1.0, 1.0, 1.0));
    float ambient = 0.2;
    float diffuse = max(dot(normal, lightDirection), 0.0);
    vec3 finalColor = out_color * (ambient + diffuse);

    out_fragment_color = vec4(finalColor, 1.0);
}