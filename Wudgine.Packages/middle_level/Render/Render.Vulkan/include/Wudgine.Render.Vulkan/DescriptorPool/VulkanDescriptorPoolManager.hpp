#pragma once

#include <vulkan/vulkan.h>
#include <vector>
#include "../VulkanRenderSettingsData.hpp"
#include "DI/DIContainer.hpp"

namespace Wudgine::Render::Vulkan {

    class VulkanDescriptorPoolManager {
    public:

        CONSTRUCTOR_ARGS_NEW(Wudgine::Render::Vulkan::VulkanDescriptorPoolManager,
                         Wu::DI::OpaqueHandle<VkDevice>,
                         Wudgine::Render::Vulkan::VulkanRenderSettingsData
        );
        VulkanDescriptorPoolManager(std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice>> device, std::shared_ptr<VulkanRenderSettingsData> vulkanSettingsData);

        ~VulkanDescriptorPoolManager();

        VulkanDescriptorPoolManager(const VulkanDescriptorPoolManager &) = delete;

        VulkanDescriptorPoolManager &operator=(const VulkanDescriptorPoolManager &) = delete;

        // Метод для получения пула для текущего кадра
        VkDescriptorPool GetPool(uint32_t frameIndex);

        // Метод для сброса всех пулов (вызывается в начале кадра)
        void ResetPools();

    private:
        std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice>> m_device;
        std::shared_ptr<VulkanRenderSettingsData> m_settingsData;
        std::vector<VkDescriptorPool> m_pools;

        void createPools();
    };

}
