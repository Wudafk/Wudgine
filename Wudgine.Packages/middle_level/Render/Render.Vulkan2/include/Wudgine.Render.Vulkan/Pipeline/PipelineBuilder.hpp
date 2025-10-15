#pragma once

#include "Wudgine.Render.Vulkan/VulkanTypes.hpp"
#include <vector>
#include "PipelineConfiguration.hpp"
#include "DI/DIContainer.hpp"

namespace Wudgine::Render::Vulkan {

    class PipelineBuilder {
    public:
        // ✅ Обновленный конструктор. Он больше не нуждается в layouts,
        // так как эта информация будет передана в build.
        CONSTRUCTOR_ARGS_NEW(Wudgine::Render::Vulkan::PipelineBuilder,
                         Wu::DI::OpaqueHandle<VkDevice>,
                         Wu::DI::OpaqueHandle<VkPhysicalDevice>
        );
        PipelineBuilder(
                std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice>> device,
                std::shared_ptr<Wu::DI::OpaqueHandle<VkRenderPass>> renderPass
        );

        // Деструктор
        ~PipelineBuilder() = default;

        // Методы для пошаговой настройки пайплайна.
        PipelineBuilder &setShaders(VkShaderModule vertShader, VkShaderModule fragShader);

        PipelineBuilder &setRasterizer(VkPolygonMode polygonMode, VkCullModeFlagBits cullMode, VkFrontFace frontFace);

        PipelineBuilder &setDepthState(bool depthTestEnable, bool depthWriteEnable, VkCompareOp compareOp);

        PipelineBuilder &setUI(bool isUI);

        PipelineBuilder &
        setColorBlendState(bool alphaBlending, VkBlendFactor srcColorBlendFactor, VkBlendFactor dstColorBlendFactor);

        // ✅ Обновленный метод build, который принимает VkPipelineLayout
        VkPipeline build(VkPipelineLayout pipelineLayout, const VkExtent2D &extent, VkRenderPass renderPass);

    private:
        std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice>> m_device;
        std::shared_ptr<Wu::DI::OpaqueHandle<VkRenderPass>> m_renderPass;

        // Внутренние поля для хранения всех настроек пайплайна
        VkPipelineShaderStageCreateInfo m_shaderStages[2];
        VkPipelineInputAssemblyStateCreateInfo m_inputAssembly;
        VkPipelineRasterizationStateCreateInfo m_rasterizer;
        VkPipelineDepthStencilStateCreateInfo m_depthStencil;
        VkPipelineColorBlendAttachmentState m_colorBlendAttachment;
        bool isUI;
    };

}
