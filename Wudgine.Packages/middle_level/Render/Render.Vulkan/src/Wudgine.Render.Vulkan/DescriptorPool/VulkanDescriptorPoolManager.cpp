#include "Wudgine.Render.Vulkan/DescriptorPool/VulkanDescriptorPoolManager.hpp"
#include <stdexcept>
#include <array>

using namespace Wudgine::Render::Vulkan;

VulkanDescriptorPoolManager::VulkanDescriptorPoolManager(std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice>> device, std::shared_ptr<VulkanRenderSettingsData> settingsData)
        : m_device(device), m_settingsData(settingsData) {
    createPools();
    DEBUG::Log("VulkanDescriptorPoolManager m_pools.size = " + std::to_string(m_pools.size()));
}

VulkanDescriptorPoolManager::~VulkanDescriptorPoolManager() {
    for (auto pool : m_pools) {
        vkDestroyDescriptorPool(m_device->handle, pool, nullptr);
    }
}

void VulkanDescriptorPoolManager::createPools() {
    // В реальном движке эти значения должны быть настроены
    // так, чтобы они покрывали самый 'тяжелый' кадр.
    const uint32_t maxSets = 1000;
    const uint32_t maxUbos = 500;
    const uint32_t maxStaticUbos = 100;
    const uint32_t maxTextures = 500;

    std::array<VkDescriptorPoolSize, 3> poolSizes{};
    poolSizes[0].type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC;
    poolSizes[0].descriptorCount = maxUbos;
    poolSizes[1].type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    poolSizes[1].descriptorCount = maxTextures;
    poolSizes[2].type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    poolSizes[2].descriptorCount = maxStaticUbos;

    VkDescriptorPoolCreateInfo poolInfo{};
    poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    poolInfo.poolSizeCount = static_cast<uint32_t>(poolSizes.size());
    poolInfo.pPoolSizes = poolSizes.data();
    poolInfo.maxSets = maxSets;
    poolInfo.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;

    m_pools.resize(m_settingsData->GetMaxFramesInFlight());
    for (size_t i = 0; i < m_settingsData->GetMaxFramesInFlight(); i++) {
        if (vkCreateDescriptorPool(m_device->handle, &poolInfo, nullptr, &m_pools[i]) != VK_SUCCESS) {
            DEBUG::Throw("Failed to create descriptor pool!");
        }
    }
}

VkDescriptorPool VulkanDescriptorPoolManager::GetPool(uint32_t frameIndex) {
    _w();
//    DEBUG::Log("m_pools.size = " + std::to_string(m_pools.size()));
//    auto maxFramesInFlight = _w(m_settingsData->GetMaxFramesInFlight());
    return m_pools[frameIndex % 2];
}

void VulkanDescriptorPoolManager::ResetPools() {
    for (auto pool : m_pools) {
        vkResetDescriptorPool(m_device->handle, pool, 0);
    }
}