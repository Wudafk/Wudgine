#pragma once

#include "Wudgine.Asset.Mesh/Types/MeshId.hpp"
#include "Wudgine.Asset.Material/Types/MaterialId.hpp"
#include "Wudgine.Math/Math.hpp"

namespace Wudgine::Render {
    using namespace Wudgine::Asset;

// Простая структура, которая представляет объект, который можно отрисовать
    struct Renderable {
        Wudgine::Asset::Mesh::MeshId meshId;
        Wudgine::Asset::Material::MaterialId materialId;
        Math::mat4 transform;
    };

}