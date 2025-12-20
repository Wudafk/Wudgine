#pragma once

#include "Wudgine.Asset.Mesh/Types/MeshId.hpp"
#include "Wudgine.Asset.Material/Types/MaterialId.hpp"
#include "Wudgine.Math/Math.hpp"

namespace Wudgine::Render {
    using namespace Wudgine::Asset;

// Простая структура, которая представляет объект, который можно отрисовать
    struct UIRenderable {
        Material::MaterialId materialId; // GUID текстуры для UI
        Math::vec2 position; // Позиция (например, в normalized device coordinates, NDC)
        Math::vec2 size;     // Размер (например, в NDC)
        Math::vec4 color;    // Цвет (для тонирования или если нет текстуры)
        float opacity;
    };

}
