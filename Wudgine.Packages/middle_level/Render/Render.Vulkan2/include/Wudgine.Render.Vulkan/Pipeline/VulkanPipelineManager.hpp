#pragma once

#include "PipelineConfiguration.hpp"
#include "PipelineBuilder.hpp"
#include "Wudgine.Render.Vulkan/VulkanTypes.hpp"
#include <unordered_map>
#include <memory>
#include "Wudgine.Asset/AssetRegistry.hpp"

namespace Wudgine::Render::Vulkan {

    class VulkanPipelineManager {
    public:

        CONSTRUCTOR_ARGS_NEW(Wudgine::Render::Vulkan::VulkanPipelineManager,
                         Wu::DI::OpaqueHandle<VkDevice>,
                         Wu::DI::OpaqueHandle<VkRenderPass>,
                         Wudgine::Asset::AssetRegistry,
                         Wu::DI::OpaqueHandle<VkExtent2D>
        );

        VulkanPipelineManager(std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice>> device,
                              std::shared_ptr<Wu::DI::OpaqueHandle<VkRenderPass>> renderPass,
                              std::shared_ptr<Wudgine::Asset::AssetRegistry> assetRegistry,
                              std::shared_ptr<const Wu::DI::OpaqueHandle<VkExtent2D>> extent);

        ~VulkanPipelineManager();

        VkPipeline getPipeline(const PipelineConfiguration &config, VkPipelineLayout pipelineLayout, VkRenderPass renderPass);

        VkPipelineLayout getPipelineLayout(VkDescriptorSetLayout descriptorSetLayout);

    private:
        std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice>> m_device;
        std::shared_ptr<Wu::DI::OpaqueHandle<VkRenderPass>> m_renderPass;
        std::shared_ptr<Wudgine::Asset::AssetRegistry> m_assetRegistry;
        std::shared_ptr<const Wu::DI::OpaqueHandle<VkExtent2D>> m_extent;

        // ✅ Ключ кэша для пайплайнов теперь состоит из конфига И лейаута
        struct PipelineCacheKey {
            PipelineConfiguration config;
            VkPipelineLayout layout;
            VkRenderPass renderPass;

            bool operator==(const PipelineCacheKey &other) const {
                return config == other.config && layout == other.layout && renderPass == other.renderPass;
            }
        };

        struct PipelineCacheKeyHasher {
            std::size_t operator()(const PipelineCacheKey &k) const {
                // ✅ ИСПРАВЛЕНО: Правильно используем PipelineConfigurationHasher для хеширования конфига
                // и хешируем сам VkPipelineLayout.
                return PipelineConfigurationHasher{}(k.config) ^ std::hash<VkPipelineLayout>{}(k.layout);
            }
        };

        std::unordered_map<PipelineCacheKey, VkPipeline, PipelineCacheKeyHasher> m_pipelineCache;
        std::unordered_map<VkDescriptorSetLayout, VkPipelineLayout> m_pipelineLayoutCache;

        PipelineBuilder m_builder;
    };

}