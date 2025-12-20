#pragma once

#include "Wudgine.Asset.Material/Types/MaterialId.hpp"
#include "Wudgine.Asset.Texture/Types/TextureAsset.hpp"
#include "Wudgine.RenderGraph/RenderGraphNode.hpp"
#include "Wudgine.RenderGraph/RenderGraphContext.hpp"
#include "Wudgine.Asset/AssetGUID.hpp"
#include "Wudgine.Math/Math.hpp"

namespace Wudgine::RenderGraph::Vulkan {

    class VulkanDrawUINode : public RenderGraphNode {
    public:
        explicit VulkanDrawUINode(
                Asset::Material::MaterialId materialId,
                const Math::mat4& transform = Math::mat4(1.0f)
        );

        void Execute(const RenderGraphContext& context) override;
        [[nodiscard]] const std::vector<RenderGraphResource>& GetInputResources() const override;
        [[nodiscard]] const std::vector<RenderGraphResource>& GetOutputResources() const override;

        // Метод для подмены текстуры на лету
        Asset::Material::MaterialId GetMaterialId() {
            return m_materialId;
        }

    private:
        Asset::Material::MaterialId m_materialId;

        Math::mat4 m_transform;

        // Входные и выходные ресурсы для графа
        std::vector<RenderGraphResource> m_inputResources;
        std::vector<RenderGraphResource> m_outputResources;
    };

} // namespace Wudgine::RenderGraph::Vulkan