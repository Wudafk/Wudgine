#pragma once

#include <string>
#include <functional>
#include "RenderGraphResourceType.hpp"

namespace Wudgine::RenderGraph {

// Абстрактные перечисления для доступа к ресурсам.
    enum class ResourceAccess {
        ReadOnly,
        WriteOnly,
        ReadWrite,
        Undefined
    };

// Абстрактные перечисления для лейаутов текстур.
    enum class TextureLayout {
        Undefined,
        Generic,
        ColorAttachment,
        DepthStencilAttachment,
        ShaderReadOnly,
        TransferSrc,
        TransferDst,
        Present
    };

// Структура, описывающая ресурс для рендер-графа.
    struct RenderGraphResource {
        std::string name;
        RenderGraphResourceType type;
        ResourceAccess access;
        TextureLayout layout;

        bool operator==(const RenderGraphResource &other) const {
            return name == other.name;
        }
    };

// Вспомогательная структура для использования RenderGraphResource в std::unordered_map
    struct RenderGraphResourceHasher {
        std::size_t operator()(const RenderGraphResource &k) const {
            return std::hash<std::string>()(k.name);
        }
    };

}