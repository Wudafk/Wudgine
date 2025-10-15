#pragma once

#include "Wudgine.Asset/AssetGUID.hpp"
#include "Wudgine.Asset/AssetId.hpp"

namespace Wudgine::Asset::Mesh {

    struct MeshId : public Wudgine::Asset::AssetId {
        MeshId() = default;

        explicit MeshId(const Wudgine::Asset::AssetGUID &guid) : AssetId(guid) {}
    };

}
namespace std {
    template<>
    struct hash<Wudgine::Asset::Mesh::MeshId> {
        size_t operator()(const Wudgine::Asset::Mesh::MeshId &meshId) const {
            return hash<Wudgine::Asset::AssetGUID>()(meshId.GetGUID());
        }
    };
}