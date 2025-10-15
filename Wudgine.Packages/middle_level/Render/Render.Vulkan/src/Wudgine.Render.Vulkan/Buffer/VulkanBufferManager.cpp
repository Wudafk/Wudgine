#include "Wudgine.Render.Vulkan/Buffer/VulkanBufferManager.hpp"
#include "Wudgine.Render.Vulkan/VulkanRenderer.hpp"
#include "Wudgine.Render.Vulkan/Buffer/UniformBufferObject.hpp"
#include "Wudgine.Render.Vulkan/VulkanFrameData.hpp"
#include "Wudgine.Render.Vulkan/VulkanRenderSettingsData.hpp"

using namespace Wudgine::Render::Vulkan;

VulkanBufferManager::VulkanBufferManager(
        std::shared_ptr<VulkanFrameData> frameData,
        std::shared_ptr<VulkanRenderSettingsData> renderSettingsData,
        std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice>> device,
        std::shared_ptr<Wu::DI::OpaqueHandle<VkPhysicalDevice>> physicalDevice,
        std::shared_ptr<GraphicsQueueOpaqueHandle<VkQueue>> graphicsQueue,
        std::shared_ptr<Wu::DI::OpaqueHandle<VkCommandPool>> commandPool)
        : m_frameData(frameData),
          m_renderSettingsData(renderSettingsData),
          m_device(device),
          m_physicalDevice(physicalDevice),
          m_graphicsQueue(graphicsQueue),
          m_commandPool(commandPool) {

    // Получаем выравнивание буфера с физического устройства
    VkPhysicalDeviceProperties physicalDeviceProperties;
    vkGetPhysicalDeviceProperties(m_physicalDevice->handle, &physicalDeviceProperties);
    m_minUniformBufferOffsetAlignment = physicalDeviceProperties.limits.minUniformBufferOffsetAlignment;

    createUboBuffers();
    createUiUboBuffers();
}

// Деструктор
VulkanBufferManager::~VulkanBufferManager() {
    for (size_t i = 0; i < m_buffers.size(); ++i) {
        vkUnmapMemory(m_device->handle, m_bufferMemories[i]);
        vkDestroyBuffer(m_device->handle, m_buffers[i], nullptr);
        vkFreeMemory(m_device->handle, m_bufferMemories[i], nullptr);
    }
    for (size_t i = 0; i < m_uiBuffers.size(); i++) {
        vkUnmapMemory(m_device->handle, m_uiBufferMemories[i]);
        vkDestroyBuffer(m_device->handle, m_uiBuffers[i], nullptr);
        vkFreeMemory(m_device->handle, m_uiBufferMemories[i], nullptr);
    }
}

void VulkanBufferManager::createUboBuffers() {
    // Вычисляем выровненный размер для одного UBO
    VkDeviceSize uboSize = sizeof(UniformBufferObject);
    VkDeviceSize alignedUboSize =
            (uboSize + m_minUniformBufferOffsetAlignment - 1) & ~(m_minUniformBufferOffsetAlignment - 1);

    const size_t maxObjects = 1024; // Например, 1024 объекта на кадр.
    VkDeviceSize totalBufferSize = alignedUboSize * maxObjects;

    m_buffers.resize(m_renderSettingsData->GetMaxFramesInFlight());
    m_bufferMemories.resize(m_renderSettingsData->GetMaxFramesInFlight());
    m_mappedMemories.resize(m_renderSettingsData->GetMaxFramesInFlight());

    for (size_t i = 0; i < m_renderSettingsData->GetMaxFramesInFlight(); ++i) {
        createBuffer(totalBufferSize, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
                     VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                     m_buffers[i], m_bufferMemories[i]);

        vkMapMemory(m_device->handle, m_bufferMemories[i], 0, totalBufferSize, 0, &m_mappedMemories[i]);
    }

}

void VulkanBufferManager::createUiUboBuffers() {
    VkDeviceSize uboSize = sizeof(UniformBufferObject);
    VkDeviceSize alignedUboSize = GetAlignedUboSize();

    m_uiBuffers.resize(m_renderSettingsData->GetMaxFramesInFlight());
    m_uiBufferMemories.resize(m_renderSettingsData->GetMaxFramesInFlight());
    m_uiMappedMemories.resize(m_renderSettingsData->GetMaxFramesInFlight());

    for (size_t i = 0; i < m_renderSettingsData->GetMaxFramesInFlight(); i++) {
        createBuffer(
                alignedUboSize,
                VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
                VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                m_uiBuffers[i],
                m_uiBufferMemories[i]
        );
        vkMapMemory(m_device->handle, m_uiBufferMemories[i], 0, uboSize, 0, &m_uiMappedMemories[i]);
    }
}

void VulkanBufferManager::DestroyBuffer(VkBuffer buffer, VkDeviceMemory bufferMemory) {
    if (buffer) {
        vkDestroyBuffer(m_device->handle, buffer, nullptr);
    }
    if (bufferMemory) {
        vkFreeMemory(m_device->handle, bufferMemory, nullptr);
    }
}

//uint32_t VulkanBufferManager::UpdateUbo(const UniformBufferObject& uboData, uint32_t objectIndex) {
//    // 1. Вычисляем динамический оффсет для текущего объекта
//    VkDeviceSize alignedUboSize = GetAlignedUboSize();
//    uint32_t dynamicOffset = static_cast<uint32_t>(objectIndex * alignedUboSize);
//
//    // 2. Получаем указатель на выровненную память для текущего кадра
//    void* mappedMemory = GetMappedMemory(objectIndex);
//
//    // 3. Копируем данные UBO в эту память
//    std::memcpy(static_cast<char*>(mappedMemory) + dynamicOffset, &uboData, sizeof(UniformBufferObject));
//
//    // 4. Возвращаем вычисленный оффсет
//    return dynamicOffset;
//}

VkDeviceSize VulkanBufferManager::UpdateUbo(const UniformBufferObject &ubo, uint32_t objectIndex) {
    // 1. Вычисляем динамический оффсет.
    VkDeviceSize dynamicOffset = static_cast<VkDeviceSize>(objectIndex) * GetAlignedUboSize();

    // 2. Получаем указатель на выровненную и смещенную область памяти.
    // Метод GetMappedMemory уже вычисляет смещение, так что мы можем его использовать.
    void *mappedMemory = GetMappedMemory(objectIndex);

    // 3. Копируем данные UBO в эту область памяти.
    memcpy(mappedMemory, &ubo, sizeof(ubo));

    // 4. Возвращаем вычисленный оффсет.
    return dynamicOffset;
}


//// Метод для получения свободного буфера
void *VulkanBufferManager::GetAvailableUniformBufferMapped(VkBuffer &outBuffer) {
    if (m_currentBufferIndex >= m_buffers.size()) {
        throw std::runtime_error("Uniform buffer pool exhausted! Increase the pool size.");
    }

    outBuffer = m_buffers[m_currentBufferIndex];
    void *mappedMemory = m_mappedMemories[m_currentBufferIndex];

    // ✅ Увеличиваем индекс для следующего вызова
    m_currentBufferIndex++;

    return mappedMemory;
}

//
//// Сброс счетчика
void VulkanBufferManager::Reset() {
    m_currentBufferIndex = 0;
}

// Вспомогательные методы (можно скопировать из VulkanRenderer.cpp)
void VulkanBufferManager::createBuffer(VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties,
                                       VkBuffer &buffer, VkDeviceMemory &bufferMemory) {
    VkBufferCreateInfo bufferInfo{};
    bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferInfo.size = size;
    bufferInfo.usage = usage;
    bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    if (vkCreateBuffer(m_device->handle, &bufferInfo, nullptr, &buffer) != VK_SUCCESS) {
        throw std::runtime_error("failed to create buffer!");
    }

    VkMemoryRequirements memRequirements;
    vkGetBufferMemoryRequirements(m_device->handle, buffer, &memRequirements);

    VkMemoryAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.allocationSize = memRequirements.size;
    allocInfo.memoryTypeIndex = findMemoryType(memRequirements.memoryTypeBits, properties);

    if (vkAllocateMemory(m_device->handle, &allocInfo, nullptr, &bufferMemory) != VK_SUCCESS) {
        throw std::runtime_error("failed to allocate buffer memory!");
    }
    vkBindBufferMemory(m_device->handle, buffer, bufferMemory, 0);
}

uint32_t VulkanBufferManager::findMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties) {
    VkPhysicalDeviceMemoryProperties memProperties;
    vkGetPhysicalDeviceMemoryProperties(m_physicalDevice->handle, &memProperties);
    for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++) {
        if ((typeFilter & (1 << i)) && (memProperties.memoryTypes[i].propertyFlags & properties) == properties) {
            return i;
        }
    }
    throw std::runtime_error("failed to find suitable memory type!");
}

void VulkanBufferManager::copyBuffer(VkBuffer srcBuffer, VkBuffer dstBuffer, VkDeviceSize size) {
    // Начинаем одноразовую команду
    VkCommandBuffer commandBuffer = BeginSingleTimeCommands();

    VkBufferCopy copyRegion{};
    copyRegion.srcOffset = 0; // Опционально
    copyRegion.dstOffset = 0; // Опционально
    copyRegion.size = size;
    vkCmdCopyBuffer(commandBuffer, srcBuffer, dstBuffer, 1, &copyRegion);

    // Завершаем и отправляем команду
    EndSingleTimeCommands(commandBuffer);
}

VkCommandBuffer VulkanBufferManager::BeginSingleTimeCommands() {
    VkCommandBufferAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandPool = m_commandPool->handle;
    allocInfo.commandBufferCount = 1;

    VkCommandBuffer commandBuffer;
    vkAllocateCommandBuffers(m_device->handle, &allocInfo, &commandBuffer);

    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

    vkBeginCommandBuffer(commandBuffer, &beginInfo);
    return commandBuffer;
}

void VulkanBufferManager::EndSingleTimeCommands(VkCommandBuffer commandBuffer) {
    vkEndCommandBuffer(commandBuffer);

    VkSubmitInfo submitInfo{};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = &commandBuffer;

    vkQueueSubmit(m_graphicsQueue->handle, 1, &submitInfo, VK_NULL_HANDLE);
    vkQueueWaitIdle(m_graphicsQueue->handle);

    vkFreeCommandBuffers(m_device->handle, m_commandPool->handle, 1, &commandBuffer);
}

VkDeviceSize VulkanBufferManager::GetAlignedUboSize() const {
    VkDeviceSize uboSize = sizeof(UniformBufferObject);
    return (uboSize + m_minUniformBufferOffsetAlignment - 1) & ~(m_minUniformBufferOffsetAlignment - 1);
}

VkBuffer VulkanBufferManager::GetUboBuffer(uint32_t currentFrame) const {
    return m_buffers[currentFrame];
}
VkBuffer VulkanBufferManager::GetUIUboBuffer(uint32_t currentFrame) const {
    return m_uiBuffers[currentFrame];
}

void* VulkanBufferManager::GetUIMappedMemory(uint32_t currentFrame) const {
    return m_uiMappedMemories.at(currentFrame);
}

void *VulkanBufferManager::GetMappedMemory(uint32_t objectIndex) const {
    uint32_t currentFrame = m_frameData->GetCurrentFrameIndex();// Получить текущий индекс кадра
    VkDeviceSize offset = objectIndex * GetAlignedUboSize();
    return static_cast<char *>(m_mappedMemories[currentFrame]) + offset;
}

VkBuffer VulkanBufferManager::GetBuffer() const {
    return this->GetUboBuffer(this->GetCurrentBufferIndex());
}