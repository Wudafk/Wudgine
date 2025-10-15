#pragma once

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

    private:
        Asset::AssetGUID m_textureGuid;
        Math::mat4 m_transform;

        // Входные и выходные ресурсы для графа
        std::vector<RenderGraphResource> m_inputResources;
        std::vector<RenderGraphResource> m_outputResources;
    };

} // namespace Wudgine::RenderGraph::Vulkan