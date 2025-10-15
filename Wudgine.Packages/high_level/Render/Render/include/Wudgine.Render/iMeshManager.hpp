#pragma once

#include "Wudgine.Asset/Vertex.hpp"
#include "Wudgine.Asset/UIVertex.hpp"
#include "Wudgine.Asset.Mesh/Types/MeshAsset.hpp"
#include "Wudgine.Asset.Material/Types/MaterialId.hpp"

namespace Wudgine::Render {
    using namespace Wudgine::Asset;

    class iMeshManager {
    public:
        virtual void PrepareMesh(std::shared_ptr<const Wudgine::Asset::Mesh::MeshAsset> mesh) = 0;
        virtual Wudgine::Asset::Mesh::MeshId GetOrCreateUIMesh() = 0;

//        virtual MeshId CreateAndLoadMesh(const std::vector<Vertex> &vertices, const std::vector<uint32_t> &indices) = 0;
//    virtual MeshId CreateAndLoadMesh(const std::vector<UIVertex> &vertices, const std::vector<uint32_t> &indices) = 0;
    };

}