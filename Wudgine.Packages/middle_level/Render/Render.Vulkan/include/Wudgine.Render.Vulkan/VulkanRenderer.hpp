#pragma once

#include "Vulkan.hpp"
#include "Buffer/VulkanBufferManager.hpp"
#include "Buffer/UniformBufferObject.hpp"
#include "Wudgine.Render/iRenderer.hpp"
#include "Wudgine.RenderGraph/iRenderGraph.hpp"
#include "Wudgine.Asset/Vertex.hpp"
#include "Wudgine.Asset/AssetRegistry.hpp"
#include "Wudgine.Render.Vulkan/Pipeline/VulkanPipelineManager.hpp"
#include <glm/glm.hpp>
#include <vector>
#include <memory>
#include "DI/DIContainer.hpp"

using namespace Wudgine::RenderGraph;

namespace Wudgine::Render::Vulkan {
    class VulkanMeshManager;
    class VulkanMaterialManager;
    class VulkanTextureManager;
    class VulkanPipelineManager;
    class VulkanDescriptorPoolManager;
    class VulkanFrameData;
    class VulkanRenderSettingsData;
    class VulkanBufferManager;

    class VulkanRenderer : public iRenderer {
    public:
        static std::shared_ptr<VulkanRenderer> Create(std::shared_ptr<Wu::DI::DIContainer> diContainer,
                                                      VulkanWindowParams windowParams);

        VulkanRenderer(std::shared_ptr<Wu::DI::DIContainer> diContainer,
                       std::shared_ptr<Vulkan> p_vulkan,
                       std::shared_ptr<VulkanFrameData> frameData,
                       std::shared_ptr<VulkanRenderSettingsData> renderSettingsData,
                       std::shared_ptr<VulkanBufferManager> bufferManager,
                       std::shared_ptr<VulkanDescriptorPoolManager> descriptorPoolManager
        );

        CONSTRUCTOR_ARGS_NEW(Wudgine::Render::Vulkan::VulkanRenderer,
                             Wu::DI::DIContainer,
                             Wudgine::Render::Vulkan::Vulkan,
                             Wudgine::Render::Vulkan::VulkanFrameData,
                             Wudgine::Render::Vulkan::VulkanRenderSettingsData,
                             Wudgine::Render::Vulkan::VulkanBufferManager,
                             Wudgine::Render::Vulkan::VulkanDescriptorPoolManager
        );


        ~VulkanRenderer() override;

        VulkanRenderer(const VulkanRenderer &) = delete;

        VulkanRenderer &operator=(const VulkanRenderer &) = delete;

        [[nodiscard]] std::shared_ptr<Wu::DI::OpaqueHandle<VkExtent2D> > getSwapChainExtent() const {
            return m_vulkan->getSwapChainExtent();
        }

        //        void drawFrame();

        //        void addTriangle(const glm::mat4& modelMatrix, const glm::vec3& color);
        //        void createDescriptorPool();
        //        void createDescriptorSets();

        VkRenderPass GetRenderPass() { return m_renderPass; }

        VkFramebuffer GetCurrentFramebuffer();

        //        VkImage GetCurrentSwapChainImage() { return GetVulkan().getSwapChainImages()[m_currentFrame];}
        //        uint32_t GetCurrentFrame() {return m_currentFrame;}

        //        Vulkan& GetVulkan() {return *m_vulkan;}

        //        iMeshManager* GetMeshManager() override;
        //        iMaterialManager* GetMaterialManager() override;

        //        VulkanTextureManager* GetTextureManager();
        //        VulkanBufferManager* GetBufferManager();

        //        VulkanMeshManager& GetVulkanMeshManager() { return *m_meshManager; }
        //        VulkanMaterialManager& GetVulkanMaterialManager() { return *m_materialManager; }
        //        VulkanPipelineManager& GetVulkanPipelineManager() { return *m_pipelineManager; }
        //        VulkanBufferManager& GetUniformBufferManager() { return *m_vulkanBufferManager; }

        //        void DrawFrame() override;
        void BeginFrame() override;

        void EndFrame() override;

        VkCommandBuffer &GetCurrentCommandBuffer() { return *m_currentCommandBuffer; }

        void BeginRecordCommandBuffer();

        void EndRecordCommandBuffer(VkCommandBuffer p_commandBuffer);

        VkCommandBuffer *GetCommandBuffer();

        //        std::shared_ptr<AssetRegistry> getAssetRegistry() { return AssetRegistry::GetShared(); }

        VkDescriptorPool GetDescriptorPool(uint32_t currentFrame);

        //        void SetDescriptorPool(uint32_t currentFrame, VkDescriptorPool pool);
        void ResetCurrentDescriptorPool();

        std::shared_ptr<Wu::DI::DIContainer> getDIContainer() override { return m_diContainer; }

        void BeginRenderPass(VkCommandBuffer commandBuffer, VkRect2D renderArea, bool shouldClear);

        void EndRenderPass(VkCommandBuffer commandBuffer);

    private:
        std::shared_ptr<Wu::DI::DIContainer> m_diContainer;
        std::shared_ptr<Vulkan> m_vulkan;
        std::shared_ptr<VulkanFrameData> m_frameData;
        std::shared_ptr<VulkanRenderSettingsData> m_renderSettingsData;
        std::shared_ptr<VulkanBufferManager> m_bufferManager;
        std::shared_ptr<VulkanDescriptorPoolManager> m_descriptorPoolManager; // ✅ ОБЪЯВЛЯЕМ ЧЛЕН КЛАССА

        VkCommandBuffer *m_currentCommandBuffer;
        //        uint32_t m_currentImageIndex;

        std::vector<VkDescriptorSet> m_descriptorSets;
        //        std::shared_ptr<VulkanTextureManager> m_textureManager;
        //        std::shared_ptr<VulkanMaterialManager> m_materialManager;
        //        std::shared_ptr<VulkanMeshManager> m_meshManager;
        //        std::shared_ptr<VulkanPipelineManager> m_pipelineManager;
        //        std::shared_ptr<VulkanBufferManager> m_vulkanBufferManager;

        // Ресурсы, которыми владеет рендерер
        VkRenderPass m_renderPass;
        std::vector<VkFramebuffer> m_swapChainFramebuffers;
        std::vector<VkCommandBuffer> m_commandBuffers;
        std::vector<VkSemaphore> m_imageAvailableSemaphores;
        std::vector<VkSemaphore> m_renderFinishedSemaphores;
        std::vector<VkSemaphore> m_imageRenderFinishedSemaphores; // ✅ Новый массив для семафоров презентации
        std::vector<VkFence> m_inFlightFences;
        std::vector<VkFence> m_imagesInFlight;

        // Дескрипторные ресурсы
        VkDescriptorSetLayout m_descriptorSetLayout;
        VkDescriptorPool m_descriptorPool;
        std::vector<VkDescriptorPool> m_descriptorPools;

        // Мы будем выделять дескриптор для каждого объекта в каждом кадре
        // поэтому не храним их как члены класса

        //        uint32_t m_currentFrame = 0;

        //        struct RenderObject {
        //            VkBuffer vertexBuffer;
        //            VkDeviceMemory vertexBufferMemory;
        //            uint32_t vertexCount;
        //            glm::mat4 modelMatrix;
        //        };
        //        std::vector<RenderObject> m_objectsToRender;

        // Методы инициализации
        void createRenderPass();

        void createDescriptorSetLayout();

        void createGraphicsPipeline();

        void createFramebuffers();

        void createSyncObjects();

        void createCommandBuffers();

        void createVertexBuffer(const std::vector<Vertex> &vertices, VkBuffer &vertexBuffer,
                                VkDeviceMemory &vertexBufferMemory);

        void createBuffer(VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties,
                          VkBuffer &buffer, VkDeviceMemory &bufferMemory);

        // Методы рендеринга
        void recordCommandBuffer(VkCommandBuffer commandBuffer, uint32_t imageIndex);

        std::shared_ptr<const Wu::DI::OpaqueHandle<VkImageView>> getDepthImageView() const;

        void createDepthResources();

        std::shared_ptr<Wu::DI::OpaqueHandle<VkImage> > m_depthImage;
        std::shared_ptr<Wu::DI::OpaqueHandle<VkDeviceMemory> > m_depthImageMemory;
        std::shared_ptr<Wu::DI::OpaqueHandle<VkImageView> > m_depthImageView;

        std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice> > getDevice() {
            return m_diContainer->get<Wu::DI::OpaqueHandle<VkDevice> >();
        }

        std::shared_ptr<Wu::DI::OpaqueHandle<VkCommandPool> > getCommandPool() {
            return m_diContainer->get<Wu::DI::OpaqueHandle<VkCommandPool> >();
        }

        std::shared_ptr<Wudgine::Render::Vulkan::GraphicsQueueOpaqueHandle<VkQueue> > getGraphicsQueue() {
            return m_diContainer->get<Wudgine::Render::Vulkan::GraphicsQueueOpaqueHandle<VkQueue> >();
        }

        std::shared_ptr<Wudgine::Render::Vulkan::PresentQueueOpaqueHandle<VkQueue> > getPresentQueue() {
            return m_diContainer->get<Wudgine::Render::Vulkan::PresentQueueOpaqueHandle<VkQueue> >();
        }
    };
}
