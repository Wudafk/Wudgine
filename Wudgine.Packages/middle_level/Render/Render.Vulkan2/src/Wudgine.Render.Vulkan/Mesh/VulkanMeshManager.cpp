#include "Wudgine.Render.Vulkan/Mesh/VulkanMeshManager.hpp"
#include "Wudgine.Asset.Mesh/Types/MeshId.hpp"
#include <stdexcept>
#include <iostream>
#include "Debug/Debug.hpp"

#include <vector>
#include <glm/glm.hpp>

using namespace Wudgine::Render::Vulkan;

//VulkanMeshManager::VulkanMeshManager(VkDevice device, VkPhysicalDevice physicalDevice, VkCommandPool commandPool, VkQueue graphicsQueue)
//        : m_device(device), m_physicalDevice(physicalDevice), m_commandPool(commandPool), m_graphicsQueue(graphicsQueue) {}

VulkanMeshManager::VulkanMeshManager(std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice>> device,
                                     std::shared_ptr<Wu::DI::OpaqueHandle<VkPhysicalDevice>> physicalDevice,
                                     std::shared_ptr<Wudgine::Render::Vulkan::GraphicsQueueOpaqueHandle<VkQueue>> graphicsQueue,
                                     std::shared_ptr<Wu::DI::OpaqueHandle<VkCommandPool>> commandPool
)
        : m_device(device),
          m_physicalDevice(physicalDevice),
          m_graphicsQueue(graphicsQueue),
          m_commandPool(commandPool) {}


VulkanMeshManager::~VulkanMeshManager() {
    for (auto const &[id, buffers]: m_meshCache) {
        vkDestroyBuffer(m_device->handle, buffers.indexBuffer, nullptr);
        vkFreeMemory(m_device->handle, buffers.indexBufferMemory, nullptr);
        vkDestroyBuffer(m_device->handle, buffers.vertexBuffer, nullptr);
        vkFreeMemory(m_device->handle, buffers.vertexBufferMemory, nullptr);
    }
}

template<typename T>
void VulkanMeshManager::CreateBufferFromData(const std::vector<T> &data, VkBufferUsageFlags usage, VkBuffer &buffer,
                                             VkDeviceMemory &bufferMemory) {
    VkDeviceSize bufferSize = sizeof(data[0]) * data.size();

    // 1. Создаем буфер-посредник (staging buffer) в HOST_VISIBLE памяти
    VkBuffer stagingBuffer;
    VkDeviceMemory stagingBufferMemory;
    CreateBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                 VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                 stagingBuffer, stagingBufferMemory);

    // 2. Копируем данные в буфер-посредник
    void *mappedData;
    vkMapMemory(m_device->handle, stagingBufferMemory, 0, bufferSize, 0, &mappedData);
    memcpy(mappedData, data.data(), (size_t) bufferSize);
    vkUnmapMemory(m_device->handle, stagingBufferMemory);

    // 3. Создаем финальный буфер в DEVICE_LOCAL памяти
    CreateBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_DST_BIT | usage,
                 VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, buffer, bufferMemory);

    // 4. Копируем данные из буфера-посредника в финальный буфер
    CopyBuffer(stagingBuffer, buffer, bufferSize);

    // 5. Очищаем буфер-посредник
    vkDestroyBuffer(m_device->handle, stagingBuffer, nullptr);
    vkFreeMemory(m_device->handle, stagingBufferMemory, nullptr);
}

void VulkanMeshManager::PrepareMesh(std::shared_ptr<const MeshAsset> meshPtr) {
    DEBUG::Log("1 Vulkan PrepareMesh");

    const MeshAsset &meshAsset = *(meshPtr.get());
    DEBUG::Log("2 Vulkan PrepareMesh");
    //TODO: тут ошибка !! 85682 Segmentation fault: 11
    // что-то не так с meshAsset
//    auto meshId = meshAsset.getId();
    auto meshId = meshPtr->GetId();
    auto meshGUID = meshId.GetGUID();
    DEBUG::Log("3 Vulkan PrepareMesh");

    if (m_meshCache.find(meshGUID) != m_meshCache.end()) {
        DEBUG::Log("Mesh " + meshGUID.ToString() + " already in Vulkan cache.");
        return; // Уже загружено в GPU
    }
    DEBUG::Log("4 Vulkan PrepareMesh");


//    // 1. Загружаем ассет меша из AssetRegistry
//    auto meshAsset = m_assetRegistry->Load<Wudgine::Asset::Mesh>(meshId.GetGUID());
//    if (!meshAsset) {
//        DEBUG::Throw("Failed to load Mesh asset with ID " + meshId.GetGUID().ToString());
//    }

    auto &meshData = meshAsset.GetData();
    DEBUG::Log("5 Vulkan PrepareMesh");

    // 2. Получаем данные вершин и индексов
// Создаем единственный, интерливированный вектор вершин
    std::vector<Vertex> vertices;
    vertices.reserve(meshData.positions.size());

    // Объединяем все данные в один вектор Vertex
    for (size_t i = 0; i < meshData.positions.size(); ++i) {
        Vertex vertex = {};
        vertex.pos = meshData.positions[i];
        if (i < meshData.normals.size()) {
            vertex.normal = meshData.normals[i];
        }
        if (i < meshData.tangents.size()) {
            vertex.tangent = meshData.tangents[i];
        }
        if (i < meshData.texCoords.size()) {
            vertex.texCoord = meshData.texCoords[i];
        }
        vertices.push_back(vertex);
    }
    DEBUG::Log("6 Vulkan PrepareMesh");

    const auto &indices = meshData.indices;
    DEBUG::Log("7 Vulkan PrepareMesh");


    // 3. Создаем буферы на GPU (ваша текущая логика)
    VkBuffer vertexBuffer;
    VkDeviceMemory vertexBufferMemory;
    CreateBufferFromData(vertices, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, vertexBuffer, vertexBufferMemory);

    VkBuffer indexBuffer;
    VkDeviceMemory indexBufferMemory;
    CreateBufferFromData(indices, VK_BUFFER_USAGE_INDEX_BUFFER_BIT, indexBuffer, indexBufferMemory);
    DEBUG::Log("8 Vulkan PrepareMesh");

    // 4. Кэшируем буферы
    m_meshCache[meshGUID] = {
            vertexBuffer,
            vertexBufferMemory,
            indexBuffer,
            indexBufferMemory,
            static_cast<uint32_t>(indices.size())
    };
    DEBUG::Log("9 Vulkan PrepareMesh");

    DEBUG::Log("Mesh " + meshGUID.ToString() + " loaded into Vulkan buffers.");
}

const VulkanMeshBuffers &VulkanMeshManager::GetMeshBuffers(MeshId meshId) const {
    auto it = m_meshCache.find(meshId.GetGUID());
    if (it == m_meshCache.end()) {
        throw std::runtime_error("Mesh not found in cache!");
    }
    return it->second;
}

void VulkanMeshManager::CreateBuffer(VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties,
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
    allocInfo.memoryTypeIndex = FindMemoryType(memRequirements.memoryTypeBits, properties);

    if (vkAllocateMemory(m_device->handle, &allocInfo, nullptr, &bufferMemory) != VK_SUCCESS) {
        throw std::runtime_error("failed to allocate buffer memory!");
    }

    vkBindBufferMemory(m_device->handle, buffer, bufferMemory, 0);
}

void VulkanMeshManager::CopyBuffer(VkBuffer srcBuffer, VkBuffer dstBuffer, VkDeviceSize size) {
    VkCommandBuffer commandBuffer = BeginSingleTimeCommands();

    VkBufferCopy copyRegion{};
    copyRegion.srcOffset = 0;
    copyRegion.dstOffset = 0;
    copyRegion.size = size;
    vkCmdCopyBuffer(commandBuffer, srcBuffer, dstBuffer, 1, &copyRegion);

    EndSingleTimeCommands(commandBuffer);
}

uint32_t VulkanMeshManager::FindMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties) {
    VkPhysicalDeviceMemoryProperties memProperties;
    vkGetPhysicalDeviceMemoryProperties(m_physicalDevice->handle, &memProperties);
    for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++) {
        if ((typeFilter & (1 << i)) && (memProperties.memoryTypes[i].propertyFlags & properties) == properties) {
            return i;
        }
    }
    throw std::runtime_error("failed to find suitable memory type!");
}

VkCommandBuffer VulkanMeshManager::BeginSingleTimeCommands() {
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

void VulkanMeshManager::EndSingleTimeCommands(VkCommandBuffer commandBuffer) {
    vkEndCommandBuffer(commandBuffer);

    VkSubmitInfo submitInfo{};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = &commandBuffer;

    vkQueueSubmit(m_graphicsQueue->handle, 1, &submitInfo, VK_NULL_HANDLE);
    vkQueueWaitIdle(m_graphicsQueue->handle);

    vkFreeCommandBuffers(m_device->handle, m_commandPool->handle, 1, &commandBuffer);
}


//MeshId VulkanMeshManager::generateNextMeshId() {
//    return MeshId(++m_nextMeshId);
//}

void VulkanMeshManager::DestroyMesh(MeshId meshId) {
    auto it = m_meshCache.find(meshId.GetGUID());
    if (it != m_meshCache.end()) {
        auto &buffers = it->second;
        vkDestroyBuffer(m_device->handle, buffers.indexBuffer, nullptr);
        vkFreeMemory(m_device->handle, buffers.indexBufferMemory, nullptr);
        vkDestroyBuffer(m_device->handle, buffers.vertexBuffer, nullptr);
        vkFreeMemory(m_device->handle, buffers.vertexBufferMemory, nullptr);
        m_meshCache.erase(it);
    }
}
//
//#include "Wudgine.Render.Vulkan/Mesh/VulkanMeshManager.hpp"
//#include <stdexcept>
//#include <vector>
//#include <glm/glm.hpp>

Wudgine::Asset::Mesh::MeshId VulkanMeshManager::GetOrCreateUIMesh() {
    // 1. Проверяем кэш
    auto it = m_meshCache.find(UI_MESH_GUID);
    if (it != m_meshCache.end()) {
        return Wudgine::Asset::Mesh::MeshId(it->first); // Возвращаем существующий MeshId
    }

    // 2. Если меша нет в кэше, создаем его
    // Вершины для простого 2D-квадрата в NDC
    // Включаем позицию и текстурные координаты
    struct UIVertex {
        glm::vec3 pos;
        glm::vec2 texCoord;
    };

//    std::vector<UIVertex> vertices = {
//            {{-1.0f, -1.0f, 0.0f}, {0.0f, 1.0f}}, // Нижний левый
//            {{1.0f,  -1.0f, 0.0f}, {1.0f, 1.0f}},  // Нижний правый
//            {{1.0f,  1.0f,  0.0f}, {1.0f, 0.0f}},   // Верхний правый
//            {{-1.0f, 1.0f,  0.0f}, {0.0f, 0.0f}}   // Верхний левый
//    };
//    std::vector<UIVertex> vertices = {
//            {{0.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},       // Нижний левый
//            {{200.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},     // Нижний правый
//            {{200.0f, 200.0f, 0.0f}, {1.0f, 0.0f}},   // Верхний правый
//            {{0.0f, 200.0f, 0.0f}, {0.0f, 0.0f}}      // Верхний левый
//    };
    std::vector<UIVertex> vertices = {
            {{-0.5f, -0.5f, 0.0f}, {0.0f, 1.0f}}, // Нижний левый
            {{0.5f,  -0.5f, 0.0f}, {1.0f, 1.0f}},  // Нижний правый
            {{0.5f,  0.5f,  0.0f}, {1.0f, 0.0f}},   // Верхний правый
            {{-0.5f, 0.5f,  0.0f}, {0.0f, 0.0f}}   // Верхний левый
    };

    // Индексы для отрисовки двух треугольников
    std::vector<uint32_t> indices = {
            0, 1, 2, // Первый треугольник
            2, 3, 0  // Второй треугольник
    };

    VkBuffer vertexBuffer;
    VkDeviceMemory vertexBufferMemory;
    CreateBufferFromData(vertices, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, vertexBuffer, vertexBufferMemory);

    VkBuffer indexBuffer;
    VkDeviceMemory indexBufferMemory;
    CreateBufferFromData(indices, VK_BUFFER_USAGE_INDEX_BUFFER_BIT, indexBuffer, indexBufferMemory);

//     Создаем буферы на GPU из наших данных
//    CreateBufferFromData(vertices, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, buffers.vertexBuffer, buffers.vertexBufferMemory);
//    CreateBufferFromData(indices, VK_BUFFER_USAGE_INDEX_BUFFER_BIT, buffers.indexBuffer, buffers.indexBufferMemory);

    // 3. Сохраняем меш в кэше
    m_meshCache[UI_MESH_GUID] = {
            vertexBuffer,
            vertexBufferMemory,
            indexBuffer,
            indexBufferMemory,
            static_cast<uint32_t>(indices.size())
    };

    // 4. Возвращаем идентификатор созданного меша
    return Wudgine::Asset::Mesh::MeshId(UI_MESH_GUID);
}