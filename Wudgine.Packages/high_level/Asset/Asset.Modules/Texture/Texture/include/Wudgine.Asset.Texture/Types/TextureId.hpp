#pragma once

#include "Wudgine.Asset/AssetGUID.hpp"
#include "Wudgine.Asset/AssetId.hpp"

namespace Wudgine::Asset::Texture {

    struct TextureId : public Wudgine::Asset::AssetId {
        TextureId() = default;

        explicit TextureId(const Wudgine::Asset::AssetGUID &guid) : AssetId(guid) {}
    };

}
namespace std {
    template<>
    struct hash<Wudgine::Asset::Texture::TextureId> {
        size_t operator()(const Wudgine::Asset::Texture::TextureId &textureId) const {
            return hash<Wudgine::Asset::AssetGUID>()(textureId.GetGUID());
        }
    };
}