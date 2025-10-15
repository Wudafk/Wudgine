#include "Wudgine.RenderGraph.Vulkan2/VulkanRenderGraph.hpp"
#include <iostream>
#include <set>

#include "vulkan/vulkan_core.h"

// ЗАГЛУШКИ VULKAN API ДЛЯ ДЕМОНСТРАЦИИ
// В реальном проекте здесь будут настоящие вызовы
void CreateDummyVulkanImage(VkDevice device, VkFormat format, VkImage* pImage, VkImageView* pView) {
    *pImage = (VkImage)(size_t)rand();
    *pView = (VkImageView)(size_t)rand();
    std::cout << "    [Vulkan API Stub] Created VkImage & VkImageView for format " << format << std::endl;
}

void CreateDummyVulkanRenderPass(VkDevice device, const std::vector<std::string>& attachments, VkRenderPass* pRp) {
    *pRp = (VkRenderPass)(size_t)rand();
    std::cout << "    [Vulkan API Stub] Created VkRenderPass with " << attachments.size() << " attachments" << std::endl;
}

void CreateDummyVulkanFramebuffer(VkDevice device, VkRenderPass rp, const std::vector<std::string>& attachments, VkFramebuffer* pFb) {
    *pFb = (VkFramebuffer)(size_t)rand();
    std::cout << "    [Vulkan API Stub] Created VkFramebuffer with " << attachments.size() << " attachments" << std::endl;
}

void DestroyDummyVulkanObjects(VkDevice, CompiledGraph& graph) {
     if (!graph.passes.empty() || !graph.physicalResources.empty()) {
        std::cout << "  Destroying compiled graph objects..." << std::endl;
     }
}
// КОНЕЦ ЗАГЛУШЕК

VulkanRenderGraph::VulkanRenderGraph(VkDevice device) : m_device(device) {}

VulkanRenderGraph::~VulkanRenderGraph() {
    DestroyCompiledGraph();
}

void VulkanRenderGraph::DestroyCompiledGraph() {
    DestroyDummyVulkanObjects(m_device, m_compiledGraph);
    m_compiledGraph = {};
}

void VulkanRenderGraph::TransitionImageLayout(VkCommandBuffer cmd, VkImage image, VkImageLayout oldLayout, VkImageLayout newLayout) {
    // В реальном коде здесь будет vkCmdPipelineBarrier
    std::cout << "        [BARRIER] Transitioning image from " << oldLayout << " to " << newLayout << std::endl;
}


void VulkanRenderGraph::CreatePhysicalTexture(RGPhysicalResource& res, const GraphPassBuilder::CreatedResourceInfo& info) {
    CreateDummyVulkanImage(m_device, info.format, &res.image, &res.imageView);
    res.currentLayout = VK_IMAGE_LAYOUT_UNDEFINED;
}


void VulkanRenderGraph::CompileAndExecute(RenderGraphBuilder& builder, VkCommandBuffer cmd) {
    std::cout << "\n--- Render Graph: COMPILE & EXECUTE ---\n";
    DestroyCompiledGraph();

    auto& passes = builder.GetPasses();
    if (passes.empty()) return;

    // === ФАЗА 1: Анализ зависимостей и ресурсов ===
    std::cout << "1. Analyzing dependencies...\n";
    // Регистрация внешнего ресурса
    m_compiledGraph.physicalResources["swapchain_image"];

    for (const auto& pass : passes) {
        for (const auto& [name, info] : pass->GetCreatedResourceInfo()) {
            m_compiledGraph.physicalResources.try_emplace(name);
        }
    }

    // === ФАЗА 2: Отсечение неиспользуемых проходов (Culling) ===
    std::cout << "2. Culling unused passes...\n";
    std::set<std::string> requiredResources;
    requiredResources.insert("swapchain_image"); // Начинаем с конечной цели

    std::vector<const GraphPassBuilder*> culledPasses;
    for (int i = passes.size() - 1; i >= 0; --i) {
        const auto& pass = passes[i];
        bool needed = false;
        for (const auto& writeTarget : pass->GetWrites()) {
            if (requiredResources.count(writeTarget)) {
                needed = true;
                break;
            }
        }

        if (needed) {
            culledPasses.insert(culledPasses.begin(), pass.get());
            for (const auto& readSource : pass->GetReads()) {
                requiredResources.insert(readSource);
            }
        }
    }
    std::cout << "  Culled " << (passes.size() - culledPasses.size()) << " passes. " << culledPasses.size() << " remain.\n";

    // === ФАЗА 3: Выделение физических ресурсов ===
    std::cout << "3. Allocating physical resources...\n";
    for (const auto& pass : culledPasses) {
         for (const auto& [name, info] : pass->GetCreatedResourceInfo()) {
             // Создаем только те, что реально нужны
             if(requiredResources.count(name)) {
                CreatePhysicalTexture(m_compiledGraph.physicalResources.at(name), info);
             }
         }
    }

    // === ФАЗА 4: Создание физических VkRenderPass и VkFramebuffer ===
    std::cout << "4. Creating Vulkan RenderPasses and Framebuffers...\n";
    for (const auto* passBuilder : culledPasses) {
        CompiledPass compiledPass;
        compiledPass.name = passBuilder->GetName();
        compiledPass.sourcePass = passBuilder;

        CreateDummyVulkanRenderPass(m_device, passBuilder->GetWrites(), &compiledPass.renderPass);
        CreateDummyVulkanFramebuffer(m_device, compiledPass.renderPass, passBuilder->GetWrites(), &compiledPass.framebuffer);

        m_compiledGraph.passes.push_back(compiledPass);
    }


    // === ФАЗА 5: Выполнение и вставка барьеров ===
    std::cout << "5. Executing passes and inserting barriers...\n";
    PassContext context(cmd, builder.GetBlackboard(), m_compiledGraph.physicalResources);

    for (const auto& compiledPass : m_compiledGraph.passes) {
        std::cout << "  -> Executing pass: " << compiledPass.name << std::endl;

        // 1. ВСТАВКА БАРЬЕРОВ
        // Входы: переводим в SHADER_READ_ONLY_OPTIMAL
        for (const auto& resourceName : compiledPass.sourcePass->GetReads()) {
            auto& physicalRes = m_compiledGraph.physicalResources.at(resourceName);
            if (physicalRes.currentLayout != VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL) {
                TransitionImageLayout(cmd, physicalRes.image, physicalRes.currentLayout, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
                physicalRes.currentLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
            }
        }
        // Выходы: переводим в COLOR_ATTACHMENT_OPTIMAL
        for (const auto& resourceName : compiledPass.sourcePass->GetWrites()) {
             auto& physicalRes = m_compiledGraph.physicalResources.at(resourceName);
             if (physicalRes.currentLayout != VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL) {
                TransitionImageLayout(cmd, physicalRes.image, physicalRes.currentLayout, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
                physicalRes.currentLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
             }
        }

        // 2. НАЧАЛО RENDER PASS
        // vkCmdBeginRenderPass(...);
        std::cout << "        vkCmdBeginRenderPass(" << compiledPass.name << ");\n";

        // 3. ВЫЗОВ ЛОГИКИ ПОЛЬЗОВАТЕЛЯ
        compiledPass.sourcePass->GetCallback()(context);

        // 4. ЗАВЕРШЕНИЕ RENDER PASS
        std::cout << "        vkCmdEndRenderPass(" << compiledPass.name << ");\n";
    }
     std::cout << "--- Render Graph: EXECUTION FINISHED ---\n";
}