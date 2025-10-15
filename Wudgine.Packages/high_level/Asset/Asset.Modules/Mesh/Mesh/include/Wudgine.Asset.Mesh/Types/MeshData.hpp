#pragma once

#include "Wudgine.Asset/iAsset.hpp"
#include "Wudgine.Asset/AssetGUID.hpp"
#include "glm/glm.hpp"
#include <vector>

namespace Wudgine::Asset::Mesh {

    struct MeshData {
    public:

        struct Bounds {
        };

        std::vector<glm::vec3> positions;
        std::vector<glm::vec3> normals;
        std::vector<glm::vec4> tangents;
        std::vector<glm::vec2> texCoords;
        std::vector<unsigned short> indices;

        Bounds bounds;
    };

}