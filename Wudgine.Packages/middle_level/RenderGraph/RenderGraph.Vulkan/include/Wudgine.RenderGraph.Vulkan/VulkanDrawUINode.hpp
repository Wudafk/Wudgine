#pragma once

#include "Wudgine.Asset.Texture/Types/TextureAsset.hpp"
#include "Wudgine.RenderGraph/RenderGraphNode.hpp"
#include "Wudgine.RenderGraph/RenderGraphContext.hpp"
#include "Wudgine.Asset/AssetGUID.hpp"
#include "Wudgine.Math/Math.hpp"

namespace Wudgine::RenderGraph::Vulkan {

    class VulkanDrawUINode : public RenderGraphNode {
    public:
        explicit VulkanDrawUINode(
                Asset::AssetGUID textureGuid,
                const Math::mat4& transform = Math::mat4(1.0f)
        );

        void Execute(const RenderGraphContext& context) override;
        [[nodiscard]] const std::vector<RenderGraphResource>& GetInputResources() const override;
        [[nodiscard]] const std::vector<RenderGraphResource>& GetOutputResources() const override;

        // Метод для подмены текстуры на лету
        void SetDynamicTexture(Wudgine::Asset::Texture::TextureId textureId) {
            m_dynamicTextureId = textureId;
            m_useDynamicTexture = true;
        }

        // Метод для подмены текстуры на лету
        Asset::AssetGUID GetTextureGuid() {
            return m_textureGuid;
        }

    private:
        Asset::AssetGUID m_textureGuid;
        Wudgine::Asset::Texture::TextureId m_dynamicTextureId; // Храним динамический ID
        bool m_useDynamicTexture = false; // Флаг использования

        Math::mat4 m_transform;

        // Входные и выходные ресурсы для графа
        std::vector<RenderGraphResource> m_inputResources;
        std::vector<RenderGraphResource> m_outputResources;
    };

} // namespace Wudgine::RenderGraph::Vulkan