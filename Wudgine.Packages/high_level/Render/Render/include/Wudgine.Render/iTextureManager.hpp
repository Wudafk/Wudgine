#pragma once

#include "Wudgine.Asset.Texture/Types/TextureId.hpp"

namespace Wudgine::Render {
    using namespace Wudgine::Asset;

    static const Wudgine::Asset::AssetGUID UI_TEXTURE_GUID = Wudgine::Asset::AssetGUID::FromPath(
            "engine_builtin_ui_texture");

    class iTextureManager {
    public:
        virtual void UpdateTextureBuffer(Wudgine::Asset::Texture::TextureId textureId, const void *buffer, int width,
                                         int height) = 0;

        virtual Wudgine::Asset::Texture::TextureId CreateRuntimeTexture(int width, int height, const std::string & prefix = "runtime") = 0;
    };

}