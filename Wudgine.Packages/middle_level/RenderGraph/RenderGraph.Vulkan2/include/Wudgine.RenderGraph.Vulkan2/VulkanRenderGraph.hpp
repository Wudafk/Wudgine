#pragma once
#include "RenderGraphBuilder.hpp"
#include <set> // Для отсечения неиспользуемых проходов

#include "Wudgine.RenderGraph/iRenderGraph.hpp"

namespace Wudgine::RenderGraph::Vulkan2 {

class VulkanRenderGraph : Wudgine::RenderGraph::iRenderGraph {
public:
    VulkanRenderGraph(VkDevice device); // Упрощенный конструктор
    ~VulkanRenderGraph();

    void CompileAndExecute(RenderGraphBuilder& builder, VkCommandBuffer cmd);

    void Clear() override {};
    void AddNode(Wudgine::Render::Renderable renderable) override {};
    void AddNode(Wudgine::Render::UIRenderable renderable) override {};
    void CompileAndExecute(std::shared_ptr<Wudgine::Render::iRenderer> p_renderer, ECS::Camera camera) override {};
private:
    // Структура для скомпилированного прохода
    struct CompiledPass {
        std::string name;
        VkRenderPass renderPass = VK_NULL_HANDLE;
        VkFramebuffer framebuffer = VK_NULL_HANDLE;
        // ДОПОЛНЕНО: Храним указатели на исходные данные для удобства
        const GraphPassBuilder* sourcePass = nullptr;
    };

    // ДОПОЛНЕНО: Структура для хранения всей скомпилированной информации
    struct CompiledGraph {
        std::vector<CompiledPass> passes;
        std::map<std::string, RGPhysicalResource> physicalResources;
    };

    void DestroyCompiledGraph();

    // ДОПОЛНЕНО: Хелперы для барьеров и создания ресурсов
    void TransitionImageLayout(
        VkCommandBuffer cmd,
        VkImage image,
        VkImageLayout oldLayout,
        VkImageLayout newLayout);

    void CreatePhysicalTexture(
        RGPhysicalResource& res,
        const GraphPassBuilder::CreatedResourceInfo& info);

    VkDevice m_device;
    // ДОПОЛНЕНО: Храним скомпилированный граф
    CompiledGraph m_compiledGraph;
};

}