#pragma once

#include "Wudgine.Asset/AssetGUID.hpp"
#include "Wudgine.Asset/AssetId.hpp"

namespace Wudgine::Asset::Material {

    struct MaterialId : public AssetId {
        MaterialId() = default;
        explicit MaterialId(const AssetGUID& guid) : AssetId(guid) {}
    };

}

namespace std {
    template<>
    struct hash<Wudgine::Asset::Material::MaterialId> {
        size_t operator()(const Wudgine::Asset::Material::MaterialId& materialId) const {
            return hash<Wudgine::Asset::AssetGUID>()(materialId.GetGUID());
        }
    };
}