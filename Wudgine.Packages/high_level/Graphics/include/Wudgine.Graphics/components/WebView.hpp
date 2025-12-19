#pragma once

#include "ECS/api/iComponent.hpp"
#include <string>
#include <Wudgine.Asset.Texture/Types/TextureId.hpp>

namespace Wudgine::Graphics {
    struct WebView : ECS::iComponent<WebView, ECS::ID(Wudgine::Graphics, WebView)> {
        std::string url;
        Asset::Texture::TextureId textureId;

        WebView(std::string p_url) : url(p_url) {
        }
    };

}
