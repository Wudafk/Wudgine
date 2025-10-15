// Wudgine.Render.Vulkan/VulkanDrawMeshNode.hpp
#pragma once

#include <vector>
#include "Wudgine.Render.Vulkan/Mesh/VulkanMeshManager.hpp"
#include "Wudgine.Render.Vulkan/Material/VulkanMaterialManager.hpp"
#include "Wudgine.RenderGraph/RenderGraphNode.hpp"
#include "Wudgine.RenderGraph/RenderGraphResource.hpp"
#include "Wudgine.Asset.Mesh/Types/MeshId.hpp"
#include "Wudgine.Asset.Material/Types/MaterialId.hpp"
#include "Wudgine.Render.Vulkan/VulkanTypes.hpp"
#include "Wudgine.Math/Math.hpp"

namespace Wudgine::Render::Vulkan {
class VulkanRenderer;
}

namespace Wudgine::RenderGraph::Vulkan {
    using namespace Wudgine::Asset::Mesh;
    using namespace Wudgine::Asset::Material;


    class VulkanDrawMeshNode final : public RenderGraphNode {
    public:
        // This constructor only takes logical, API-agnostic information.
        VulkanDrawMeshNode(MeshId meshId, MaterialId materialId, const Math::mat4 &transform);

        ~VulkanDrawMeshNode() override = default;

        void Execute(const RenderGraphContext &context) override;

        const std::vector<RenderGraphResource> &GetInputResources() const override;

        const std::vector<RenderGraphResource> &GetOutputResources() const override;
        bool HasUbo(Wudgine::Render::Vulkan::VulkanRenderer* renderer) const;
        uint32_t GetTextureCount(Wudgine::Render::Vulkan::VulkanRenderer* renderer);
    private:
        MeshId m_meshId;
        MaterialId m_materialId;
        Math::mat4 m_transform;

        // No need to store manager pointers or Vulkan handles here.
        // The Execute method will retrieve them from the context.
        std::vector<RenderGraphResource> m_inputResources;
        std::vector<RenderGraphResource> m_outputResources;
    };

}