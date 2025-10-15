// Uniforms, соответствующие структуре ultralight::GPUState
struct Uniforms {
    u_Transform: mat4x4<f32>,
    u_Scalar4: vec4<f32>,
    u_Vector: vec4<f32>,
    u_ClipSize: vec2<f32>,
    u_SDF: vec4<f32>,
};

@group(0) @binding(0) var<uniform> uniforms: Uniforms;
@group(0) @binding(1) var u_TextureSampler: sampler;
@group(0) @binding(2) var u_Texture: texture_2d<f32>;

// Входные данные для вершинного шейдера
struct VertexInput {
    @location(0) a_Position: vec2<f32>,
    @location(1) a_Color: vec4<f32>,
    @location(2) a_TexCoord: vec2<f32>,
    @location(3) a_ObjCoord: vec2<f32>, // Для FillPath
};

// Выходные данные вершинного шейдера (входные для фрагментного)
struct VertexOutput {
    @builtin(position) clip_position: vec4<f32>,
    @location(0) v_Color: vec4<f32>,
    @location(1) v_TexCoord: vec2<f32>,
    @location(2) v_ObjCoord: vec2<f32>,
};

// ** Вершинный шейдер для kShaderType_Fill и kShaderType_FillPath **
@vertex
fn vs_main(in: VertexInput) -> VertexOutput {
    var out: VertexOutput;
    out.clip_position = uniforms.u_Transform * vec4<f32>(in.a_Position, 0.0, 1.0);
    out.v_Color = in.a_Color;
    out.v_TexCoord = in.a_TexCoord;
    out.v_ObjCoord = in.a_ObjCoord;
    return out;
}

// ** Фрагментный шейдер для kShaderType_Fill **
@fragment
fn fs_fill_main(in: VertexOutput) -> @location(0) vec4<f32> {
    let texColor = textureSample(u_Texture, u_TextureSampler, in.v_TexCoord);
    return in.v_Color * texColor;
}

// ** Фрагментный шейдер для kShaderType_FillPath **
// (SDF рендеринг для глифов и кривых)
@fragment
fn fs_fill_path_main(in: VertexOutput) -> @location(0) vec4<f32> {
    let texColor = textureSample(u_Texture, u_TextureSampler, in.v_TexCoord);

    // SDF параметры
    let gamma = uniforms.u_SDF.x;
    let thickness = uniforms.u_SDF.y;
    let base = uniforms.u_SDF.z;

    let dist = texColor.a;
    let val = smoothstep(base - gamma, base + gamma, dist);

    // Умножаем цвет на вычисленную альфу
    return in.v_Color * vec4<f32>(1.0, 1.0, 1.0, val);
}