#pragma once

#include <vector>
#include <memory>
#include <unordered_map>

#include "Wudgine.RenderGraph/iRenderGraph.hpp"
#include "Wudgine.RenderGraph/RenderGraphResource.hpp"
#include "Wudgine.RenderGraph/RenderGraphResourceType.hpp"
#include "Wudgine.Render.Vulkan/VulkanTypes.hpp"
#include "DI/DIContainer.hpp"
#include "Wudgine.Render.Vulkan/VulkanRenderer.hpp"
#include "Wudgine.RenderGraph/RenderGraphNode.hpp"

namespace Wudgine::Graphics {
    struct WebView;
    struct Viewport;
}

namespace Wudgine::Render::Vulkan {
    class Vulkan;
}

namespace Wudgine::RenderGraph::Vulkan {

    class VulkanRenderGraph final : public iRenderGraph {
    public:
        VulkanRenderGraph(std::shared_ptr<Wudgine::Render::Vulkan::Vulkan> p_vulkan,
        std::shared_ptr<Wudgine::Render::Vulkan::VulkanRenderer> p_vulkanRenderer,
                          std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice>> device,
                          std::shared_ptr<Wu::DI::OpaqueHandle<VkPhysicalDevice>> physicalDevice);
        CONSTRUCTOR_ARGS_NEW(Wudgine::RenderGraph::Vulkan::VulkanRenderGraph,
                         Wudgine::Render::Vulkan::Vulkan,
                         Wudgine::Render::Vulkan::VulkanRenderer,
                         Wu::DI::OpaqueHandle<VkDevice>,
                         Wu::DI::OpaqueHandle<VkPhysicalDevice>
        );
        ~VulkanRenderGraph() override;

        void Clear() override;

        void Submit(std::unique_ptr<RenderGraphNode> node);

        void BeginFrame() override;

        // Deprecated: Эти функции больше не нужны в таком виде, используйте AddNode(unique_ptr)
        void Submit(const Wudgine::Render::Renderable &renderable) override;
        void Submit(const Wudgine::Render::UIRenderable &renderable) override;


        void ExecuteViewportRender(
            const Wudgine::Graphics::Viewport& p_viewport,
            const ECS::Camera* camera,
            const Wudgine::Graphics::WebView* webView
        ) override;

        void RenderFrame(const ECS::Camera &camera, const Graphics::Viewport& viewportRect) override;
        void Present() override;

//        void CompileAndExecute(Wudgine::Render::iRenderer& p_renderer) override;
        void CompileAndExecute(std::shared_ptr<Wudgine::Render::iRenderer> p_renderer, const ECS::Camera &camera, const glm::vec4& viewportArea);

        // Метод для установки области (вызывайте его при изменении размера окна редактора или игры)
        void SetGlobalViewport(float x, float y, float width, float height) {
            m_globalViewport = {x, y, width, height};
        }
    private:
        bool m_isFirstPassOfFrame = true;

        glm::vec4 m_globalViewport = {-1.0f, -1.0f, -1.0f, -1.0f};

        std::shared_ptr<Wudgine::Render::Vulkan::Vulkan> m_vulkan;
        std::shared_ptr<Wudgine::Render::Vulkan::VulkanRenderer> m_vulkanRenderer;
        std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice>> m_device;
        std::shared_ptr<Wu::DI::OpaqueHandle<VkPhysicalDevice>> m_physicalDevice;
        std::vector<std::unique_ptr<RenderGraphNode>> m_meshNodes;
        std::vector<std::unique_ptr<RenderGraphNode>> m_uiNodes;

        glm::vec4 ConvertRelativeViewportToGlobalViewport(const Wudgine::Graphics::Viewport& relativeViewport);

        void AddNodeInternal(std::unique_ptr<RenderGraphNode> node);
        void AddUINodeInternal(std::unique_ptr<RenderGraphNode> node);

        // Вспомогательные constexpr-функции для трансляции
        constexpr VkAccessFlags GetVulkanAccessFlags(ResourceAccess access);

        constexpr VkImageLayout GetVulkanImageLayout(TextureLayout layout);

        Math::mat4 CreateTransformMatrix(const Math::vec2& position, const Math::vec2& size);
    };

// Реализация constexpr-функций
    constexpr VkAccessFlags VulkanRenderGraph::GetVulkanAccessFlags(ResourceAccess access) {
        switch (access) {
            case ResourceAccess::ReadOnly:
                return VK_ACCESS_SHADER_READ_BIT;
            case ResourceAccess::WriteOnly:
                return VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
            case ResourceAccess::ReadWrite:
                return VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_SHADER_WRITE_BIT;
            case ResourceAccess::Undefined:
                return 0;
        }
        return 0;
    }

    constexpr VkImageLayout VulkanRenderGraph::GetVulkanImageLayout(TextureLayout layout) {
        switch (layout) {
            case TextureLayout::Undefined:
                return VK_IMAGE_LAYOUT_UNDEFINED;
            case TextureLayout::Generic:
                return VK_IMAGE_LAYOUT_GENERAL;
            case TextureLayout::ColorAttachment:
                return VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
            case TextureLayout::DepthStencilAttachment:
                return VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
            case TextureLayout::ShaderReadOnly:
                return VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
            case TextureLayout::TransferSrc:
                return VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
            case TextureLayout::TransferDst:
                return VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
            case TextureLayout::Present:
                return VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
        }
        return VK_IMAGE_LAYOUT_UNDEFINED;
    }

}
