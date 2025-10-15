#pragma once

#include "Wudgine.Render.Vulkan/VulkanTypes.hpp"
#include <vector>
#include <stdexcept>
#include <memory>
#include "DI/DIContainer.hpp"

namespace Wudgine::Render::Vulkan {

    class VulkanFrameData;
    class VulkanRenderSettingsData;

    class VulkanBufferManager {
    public:
        VulkanBufferManager(
                std::shared_ptr<VulkanFrameData> frameData,
                std::shared_ptr<VulkanRenderSettingsData> renderSettingsData,
                std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice>> device,
                std::shared_ptr<Wu::DI::OpaqueHandle<VkPhysicalDevice>> physicalDevice,
                std::shared_ptr<GraphicsQueueOpaqueHandle<VkQueue>> graphicsQueue,
                std::shared_ptr<Wu::DI::OpaqueHandle<VkCommandPool>> commandPool);
        CONSTRUCTOR_ARGS_NEW(Wudgine::Render::Vulkan::VulkanBufferManager,
                         Wudgine::Render::Vulkan::VulkanFrameData,
                         Wudgine::Render::Vulkan::VulkanRenderSettingsData,
                         Wu::DI::OpaqueHandle<VkDevice>,
                         Wu::DI::OpaqueHandle<VkPhysicalDevice>,
                         Wudgine::Render::Vulkan::GraphicsQueueOpaqueHandle<VkQueue>,
                         Wu::DI::OpaqueHandle<VkCommandPool>
        );


        ~VulkanBufferManager();

        // Метод, который будет вызываться каждый кадр для получения буфера
        void *GetAvailableUniformBufferMapped(VkBuffer &outBuffer);

        // Метод для сброса счетчика в начале каждого кадра
        void Reset();

        void createBuffer(VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties, VkBuffer &buffer,
                     VkDeviceMemory &bufferMemory);

        void copyBuffer(VkBuffer srcBuffer, VkBuffer dstBuffer, VkDeviceSize size);

        VkCommandBuffer BeginSingleTimeCommands();

        void EndSingleTimeCommands(VkCommandBuffer commandBuffer);

        // ✅ Метод для получения выровненного размера
        VkDeviceSize GetAlignedUboSize() const;

        // ✅ Метод для получения единого буфера
        VkBuffer GetUboBuffer(uint32_t currentFrame) const;

        VkBuffer GetBuffer() const;

//        uint32_t UpdateUbo(const class UniformBufferObject& uboData, uint32_t objectIndex);
        VkDeviceSize UpdateUbo(const class UniformBufferObject& ubo, uint32_t objectIndex);

        // ✅ Обновленный метод для получения указателя на нужный оффсет
        void* GetMappedMemory(uint32_t objectIndex) const;
        size_t GetCurrentBufferIndex() const {return m_currentBufferIndex;}

        void DestroyBuffer(VkBuffer buffer, VkDeviceMemory bufferMemory);


        VkBuffer GetUIUboBuffer(uint32_t currentFrame) const;
        void* GetUIMappedMemory(uint32_t currentFrame) const;
    private:
        std::shared_ptr<VulkanFrameData> m_frameData;
        std::shared_ptr<VulkanRenderSettingsData> m_renderSettingsData;
        std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice>> m_device;
        std::shared_ptr<Wu::DI::OpaqueHandle<VkPhysicalDevice>> m_physicalDevice;
        std::shared_ptr<GraphicsQueueOpaqueHandle<VkQueue>> m_graphicsQueue;
        std::shared_ptr<Wu::DI::OpaqueHandle<VkCommandPool>> m_commandPool;

        VkDeviceSize m_minUniformBufferOffsetAlignment;

        std::vector<VkBuffer> m_buffers;
        std::vector<VkDeviceMemory> m_bufferMemories;
        std::vector<VkBuffer> m_uiBuffers;
        std::vector<VkDeviceMemory> m_uiBufferMemories;
        std::vector<void *> m_mappedMemories;
        std::vector<void *> m_uiMappedMemories;

        size_t m_currentBufferIndex;

        uint32_t findMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties);

        void createUboBuffers();
        void createUiUboBuffers();
    };

}
