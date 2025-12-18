#pragma once

#include "ECS/api/iComponent.hpp"
#include <string>

namespace Wudgine::Graphics {
    struct WebView : ECS::iComponent<WebView, ECS::ID(Wudgine::Graphics, WebView)> {
        std::string url;
        WebView(std::string p_url) : url(p_url) {
        }
    };

}
