#pragma once

namespace Wudgine::RenderGraph {

// Перечисление типов ресурсов, которые может использовать граф
    enum class RenderGraphResourceType {
        Buffer,
        Texture,
        // Другие типы ресурсов, например, SwapChain, DepthStencil
    };

}