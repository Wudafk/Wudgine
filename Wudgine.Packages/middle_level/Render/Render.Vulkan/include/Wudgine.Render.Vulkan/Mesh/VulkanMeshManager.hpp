#pragma once

#include <unordered_map>
#include "Wudgine.Render/iMeshManager.hpp"
#include "Wudgine.Render.Vulkan/VulkanTypes.hpp"
#include "Wudgine.RenderGraph/RenderGraphNode.hpp"
#include "Wudgine.Asset.Mesh/Types/MeshAsset.hpp"
#include "Wudgine.Math/Math.hpp"
#include "Wudgine.Asset/Vertex.hpp"
#include "DI/DIContainer.hpp"

namespace Wudgine::Render::Vulkan {
    using namespace Wudgine::Asset::Mesh;

    // Используем статический GUID для уникальной идентификации UI-меша
    static const Wudgine::Asset::AssetGUID UI_MESH_GUID = Wudgine::Asset::AssetGUID::FromPath("engine_builtin_ui_quad");


    // Вспомогательная структура для хранения Vulkan-буферов меша.
    struct VulkanMeshBuffers {
        VkBuffer vertexBuffer;
        VkDeviceMemory vertexBufferMemory;
        VkBuffer indexBuffer;
        VkDeviceMemory indexBufferMemory;
        uint32_t indexCount;
    };

    class VulkanMeshManager : public iMeshManager {
    public:
        CONSTRUCTOR_ARGS_NEW(Wudgine::Render::Vulkan::VulkanMeshManager,
                         Wu::DI::OpaqueHandle<VkDevice>,
                         Wu::DI::OpaqueHandle<VkPhysicalDevice>,
                         Wudgine::Render::Vulkan::GraphicsQueueOpaqueHandle<VkQueue>,
                         Wu::DI::OpaqueHandle<VkCommandPool>
        );
        VulkanMeshManager(std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice>> device,
                          std::shared_ptr<Wu::DI::OpaqueHandle<VkPhysicalDevice>> physicalDevice,
                          std::shared_ptr<Wudgine::Render::Vulkan::GraphicsQueueOpaqueHandle<VkQueue>> graphicsQueue,
                          std::shared_ptr<Wu::DI::OpaqueHandle<VkCommandPool>> commandPoo
        );

        ~VulkanMeshManager();

        // Загружает меш по его ID, если его нет в кэше.
        void PrepareMesh(std::shared_ptr<const MeshAsset> mesh) override;

        Wudgine::Asset::Mesh::MeshId GetOrCreateUIMesh() override;

        // Вспомогательные методы для создания и копирования буферов.
        void
        CreateBuffer(VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties, VkBuffer &buffer,
                     VkDeviceMemory &bufferMemory);

        void CopyBuffer(VkBuffer srcBuffer, VkBuffer dstBuffer, VkDeviceSize size);


        // Возвращает Vulkan-хэндлы буферов по ID.
        [[nodiscard]] const VulkanMeshBuffers &GetMeshBuffers(MeshId meshId) const;

        uint32_t FindMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties);

        VkCommandBuffer BeginSingleTimeCommands();

        void EndSingleTimeCommands(VkCommandBuffer commandBuffer);

//    template<typename T>
//    MeshId CreateAndLoadMesh(const std::vector<T>& vertices, const std::vector<uint32_t>& indices);

        void DestroyMesh(MeshId meshId);

//        MeshId CreateAndLoadMesh(const std::vector<Vertex> &vertices, const std::vector<uint32_t> &indices) {
//            // 1. Создание вершинного буфера
//            VkDeviceSize vertexBufferSize = sizeof(vertices[0]) * vertices.size();
//            VkBuffer vertexStagingBuffer;
//            VkDeviceMemory vertexStagingBufferMemory;
//            CreateBuffer(vertexBufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
//                         VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
//                         vertexStagingBuffer, vertexStagingBufferMemory);
//
//            // Копирование данных вершин
//            void *data;
//            vkMapMemory(m_device, vertexStagingBufferMemory, 0, vertexBufferSize, 0, &data);
//            memcpy(data, vertices.data(), (size_t) vertexBufferSize);
//            vkUnmapMemory(m_device, vertexStagingBufferMemory);
//
//            VkBuffer vertexBuffer;
//            VkDeviceMemory vertexBufferMemory;
//            CreateBuffer(vertexBufferSize, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
//                         VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, vertexBuffer, vertexBufferMemory);
//            CopyBuffer(vertexStagingBuffer, vertexBuffer, vertexBufferSize);
//
//            vkDestroyBuffer(m_device, vertexStagingBuffer, nullptr);
//            vkFreeMemory(m_device, vertexStagingBufferMemory, nullptr);
//
//            // 2. Создание индексного буфера (аналогично вершинному)
//            VkDeviceSize indexBufferSize = sizeof(indices[0]) * indices.size();
//            VkBuffer indexStagingBuffer;
//            VkDeviceMemory indexStagingBufferMemory;
//            CreateBuffer(indexBufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
//                         VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, indexStagingBuffer,
//                         indexStagingBufferMemory);
//
//            vkMapMemory(m_device, indexStagingBufferMemory, 0, indexBufferSize, 0, &data);
//            memcpy(data, indices.data(), (size_t) indexBufferSize);
//            vkUnmapMemory(m_device, indexStagingBufferMemory);
//
//            VkBuffer indexBuffer;
//            VkDeviceMemory indexBufferMemory;
//            CreateBuffer(indexBufferSize, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
//                         VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, indexBuffer, indexBufferMemory);
//            CopyBuffer(indexStagingBuffer, indexBuffer, indexBufferSize);
//
//            vkDestroyBuffer(m_device, indexStagingBuffer, nullptr);
//            vkFreeMemory(m_device, indexStagingBufferMemory, nullptr);
//
//            // 3. Создание MeshId и сохранение в кэш
//            MeshId newMeshId = generateNextMeshId(); // Создайте свою логику для генерации ID
//            m_meshCache[newMeshId] = {vertexBuffer, vertexBufferMemory, indexBuffer, indexBufferMemory,
//                                      static_cast<uint32_t>(indices.size())};
//            return newMeshId;
//        }
////    MeshId CreateAndLoadMesh(const std::vector<Vertex>& vertices, const std::vector<uint32_t>& indices);

    private:
        std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice>> m_device;
        std::shared_ptr<Wu::DI::OpaqueHandle<VkPhysicalDevice>> m_physicalDevice;
        std::shared_ptr<Wu::DI::OpaqueHandle<VkCommandPool>> m_commandPool;
        std::shared_ptr<Wudgine::Render::Vulkan::GraphicsQueueOpaqueHandle<VkQueue>> m_graphicsQueue;

        std::unordered_map<Wudgine::Asset::AssetGUID, VulkanMeshBuffers> m_meshCache;

        template<typename T>
        void CreateBufferFromData(const std::vector<T> &data, VkBufferUsageFlags usage, VkBuffer &buffer,
                                  VkDeviceMemory &bufferMemory);

    };

}
