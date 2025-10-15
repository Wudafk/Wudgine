#include "Wudgine.Render.Vulkan/VulkanRenderer.hpp"
#include <stdexcept>
#include <glm/gtc/matrix_transform.hpp>
#include <fstream>
#include "Debug/Debug.hpp"
#include "Wudgine.Render.Vulkan/Texture/VulkanTextureManager.hpp"
#include "Wudgine.Render.Vulkan/Material/VulkanMaterialManager.hpp"
#include "Wudgine.Render.Vulkan/DescriptorPool/VulkanDescriptorPoolManager.hpp"
#include "Wudgine.Render.Vulkan/Mesh/VulkanMeshManager.hpp"
#include "Wudgine.Render.Vulkan/VulkanFrameData.hpp"
#include "Wudgine.Render.Vulkan/VulkanRenderSettingsData.hpp"
#include "Wudgine.Asset/Vertex.hpp"
#include "Wudgine.Asset/AssetRegistry.hpp"

//static std::vector<char> readFile(const std::string& filename) {
//    std::ifstream file(filename, std::ios::ate | std::ios::binary);
//    if (!file.is_open()) {
//        throw std::runtime_error("failed to open file!");
//    }
//    size_t fileSize = (size_t)file.tellg();
//    std::vector<char> buffer(fileSize);
//    file.seekg(0);
//    file.read(buffer.data(), fileSize);
//    file.close();
//    return buffer;
//}

using namespace Wudgine::Asset;

namespace Wudgine::Render::Vulkan {

    std::shared_ptr<VulkanRenderer> VulkanRenderer::Create(std::shared_ptr<Wu::DI::DIContainer> diContainer, VulkanWindowParams windowParams)
    {
        _w();

        diContainer->Register(std::make_shared<VulkanRenderSettingsData>(VulkanRenderSettingsData{MAX_FRAMES_IN_FLIGHT}));
        diContainer->Register(std::make_shared<VulkanWindowParams>(windowParams));

        diContainer->Create<Vulkan>();
        diContainer->Create<VulkanDescriptorPoolManager>();
        diContainer->Create<VulkanFrameData>();
        diContainer->Create<VulkanBufferManager>();
        diContainer->CreatePolymorphic<VulkanRenderer, Wudgine::Render::iRenderer>();
        diContainer->CreatePolymorphic<VulkanMeshManager, Wudgine::Render::iMeshManager>();
        diContainer->CreatePolymorphic<VulkanTextureManager, Wudgine::Render::iTextureManager>();
        diContainer->Create<VulkanPipelineManager>();
        diContainer->CreatePolymorphic<VulkanMaterialManager, Wudgine::Render::iMaterialManager>();

//        diContainer->registerSingleton(diContainer->ResolveAndConstruct<Vulkan>());
//        diContainer->registerSingleton(diContainer->ResolveAndConstruct<VulkanRenderer>());
//        diContainer->registerSingleton(diContainer->ResolveAndConstruct<VulkanMeshManager>());
//        diContainer->registerSingleton(diContainer->ResolveAndConstruct<VulkanBufferManager>());
//        diContainer->registerSingleton(diContainer->ResolveAndConstruct<VulkanDescriptorPoolManager>());
//        diContainer->registerSingleton(diContainer->ResolveAndConstruct<VulkanTextureManager>());
//        diContainer->registerSingleton(diContainer->ResolveAndConstruct<VulkanPipelineManager>());
//        diContainer->registerSingleton(diContainer->ResolveAndConstruct<VulkanMaterialManager>());

        return diContainer->getOrCreate<VulkanRenderer>();
    }

//    iMeshManager* VulkanRenderer::GetMeshManager() { return static_cast<iMeshManager*>(m_meshManager.get()); }
//    iMaterialManager* VulkanRenderer::GetMaterialManager() { return static_cast<iMaterialManager*>(m_materialManager.get()); }
//    VulkanTextureManager* VulkanRenderer::GetTextureManager() { return m_textureManager.get(); }
//    VulkanBufferManager* VulkanRenderer::GetBufferManager() { return m_vulkanBufferManager.get(); }
//    PipelineManager* VulkanRenderer::GetPipelineManager() { return static_cast<PipelineManager*>(m_pipelineManager.get()); }
//    VulkanPipelineManager* VulkanRenderer::GetPipelineManager() { return m_pipelineManager.get(); }


    VulkanRenderer::VulkanRenderer(std::shared_ptr<Wu::DI::DIContainer> diContainer,
                                   std::shared_ptr<Vulkan> p_vulkan,
                                   std::shared_ptr<VulkanFrameData> vulkanFrameData,
                                   std::shared_ptr<VulkanRenderSettingsData> renderSettingsData,
                                   std::shared_ptr<VulkanBufferManager> bufferManager,
                                   std::shared_ptr<VulkanDescriptorPoolManager> descriptorPoolManager
                                   )
            : m_diContainer(diContainer), m_vulkan(p_vulkan), m_frameData(vulkanFrameData), m_renderSettingsData(renderSettingsData), m_bufferManager(bufferManager), m_descriptorPoolManager(descriptorPoolManager) {
//        m_meshManager = std::make_shared<VulkanMeshManager>(m_vulkan.getDevice(), m_vulkan.getPhysicalDevice(), m_vulkan.getCommandPool(), m_vulkan.getGraphicsQueue());

        createDepthResources();
        createRenderPass();
        createDescriptorSetLayout();
//        m_pipelineManager = std::make_shared<VulkanPipelineManager>(
//                m_vulkan.getDevice(),
//                this->GetRenderPass(),
//                Wudgine::Asset::AssetRegistry::GetShared(),         // ✅ Получаем доступ к AssetRegistry
//                m_vulkan.getSwapChainExtent()       // ✅ Получаем размеры области отрисовки
//        );
//
//        m_vulkanBufferManager = std::make_shared<VulkanBufferManager>(this, m_vulkan.getDevice(), m_vulkan.getPhysicalDevice());
//        m_textureManager = std::make_shared<VulkanTextureManager>(m_vulkan.getDevice(), m_vulkan.getPhysicalDevice(), m_vulkan.getGraphicsQueue(), m_vulkan.getCommandPool(), Wudgine::Asset::AssetRegistry::GetShared(), m_vulkanBufferManager);
//
//        m_materialManager = std::make_shared<VulkanMaterialManager>(m_vulkan.getDevice(), this->GetRenderPass(), m_vulkan.getPhysicalDevice(), Wudgine::Asset::AssetRegistry::GetShared(), m_pipelineManager, m_textureManager, m_vulkanBufferManager, MAX_FRAMES_IN_FLIGHT);

        createFramebuffers();
//        createDescriptorPool();
        createSyncObjects();
        createCommandBuffers(); // Здесь был пропущен вызов

        diContainer->Register(std::make_shared<Wu::DI::OpaqueHandle<VkRenderPass>>(Wu::DI::OpaqueHandle(m_renderPass)));
    }

    VulkanRenderer::~VulkanRenderer() {
        vkDestroyDescriptorPool(getDevice()->handle, m_descriptorPool, nullptr);
        vkDestroyDescriptorSetLayout(getDevice()->handle, m_descriptorSetLayout, nullptr);

        for (auto fence : m_inFlightFences) {
            vkDestroyFence(getDevice()->handle, fence, nullptr);
        }
        for (auto semaphore : m_renderFinishedSemaphores) {
            vkDestroySemaphore(getDevice()->handle, semaphore, nullptr);
        }
        for (auto semaphore : m_imageAvailableSemaphores) {
            vkDestroySemaphore(getDevice()->handle, semaphore, nullptr);
        }

        vkDestroyRenderPass(getDevice()->handle, m_renderPass, nullptr);

        for (auto framebuffer : m_swapChainFramebuffers) {
            vkDestroyFramebuffer(getDevice()->handle, framebuffer, nullptr);
        }
        vkFreeCommandBuffers(getDevice()->handle, getCommandPool()->handle, static_cast<uint32_t>(m_commandBuffers.size()), m_commandBuffers.data());
    }

    VkDescriptorPool VulkanRenderer::GetDescriptorPool(uint32_t currentFrame) {
        _w();
        // Delegiramo poziv na našeg menadžera za deskriptorske pulove
        return m_descriptorPoolManager->GetPool(currentFrame);
    }

    VkCommandBuffer* VulkanRenderer::GetCommandBuffer() {return &m_commandBuffers[m_frameData->GetCurrentFrameIndex()];}
    VkFramebuffer VulkanRenderer::GetCurrentFramebuffer() { return m_swapChainFramebuffers[m_frameData->GetCurrentFrameIndex()];}


    void VulkanRenderer::ResetCurrentDescriptorPool() {
        _w();

        // Получаем пул для текущего кадра

        auto currentFrame = _w(m_frameData->GetCurrentFrameIndex());
        VkDescriptorPool pool = _w(m_descriptorPoolManager->GetPool(currentFrame));
        // Сбрасываем его
        _w(vkResetDescriptorPool(getDevice()->handle, pool, 0));
    }

//    void VulkanRenderer::recreateSwapChain() {
//        // 1. Обработка свернутого окна: ждем, пока окно не станет видимым
//        int width = 0, height = 0;
//        while (width == 0 || height == 0) {
//            glfwGetFramebufferSize(m_vulkan->getWindow(), &width, &height);
//            glfwWaitEvents();
//        }
//
//        // Ждем, пока GPU не закончит все текущие операции, чтобы безопасно уничтожить ресурсы
//        vkDeviceWaitIdle(getDevice()->handle);
//
//        // 2. Очистка старых ресурсов свопчейна
//        cleanupSwapChain();
//
//        // 3. Создание нового свопчейна
//        m_vulkan->createSwapChain();
//        m_vulkan->createImageViews();
//
//        // 4. Пересоздание рендер-прохода, пайплайна и командных буферов (если необходимо)
//        m_materialManager->recreateGraphicsPipeline(m_vulkan->getSwapChainExtent());
//        createCommandBuffers(); // Пересоздаем командные буферы
//    }
//
//    void VulkanRenderer::cleanupSwapChain() {
//        // 1. Уничтожение командных буферов
//        vkFreeCommandBuffers(getDevice()->handle, getCommandPool()->handle, static_cast<uint32_t>(m_commandBuffers.size()), m_commandBuffers.data());
//
//        // 2. Уничтожение пайплайна и его лейаута
//        // В вашем коде за это отвечает MaterialManager, поэтому вызовите его методы
//        m_materialManager->destroyGraphicsPipeline(); // Пример вызова, вам нужно его реализовать
//
//        // 3. Уничтожение представлений изображений свопчейна
//        for (size_t i = 0; i < m_vulkan->getSwapChainImageViews().size(); i++) {
//            vkDestroyImageView(getDevice()->handle, m_vulkan->getSwapChainImageViews()[i], nullptr);
//        }
//        m_vulkan->getSwapChainImageViews().clear();
//
//        // 4. Уничтожение самого свопчейна
//        vkDestroySwapchainKHR(getDevice()->handle, m_vulkan->getSwapChain(), nullptr);
//    }
/*
    void VulkanRenderer::DrawFrame() {
        m_vulkanBufferManager->Reset();
        auto currentFrame = m_frameData->GetCurrentFrameIndex();
        // 1. Ожидаем, пока фенс текущего кадра будет засигнален.
        vkWaitForFences(getDevice()->handle, 1, &m_inFlightFences[currentFrame], VK_TRUE, UINT64_MAX);

        uint32_t imageIndex;
        // 2. Получаем индекс следующего доступного изображения из свопчейна.
        VkResult result = vkAcquireNextImageKHR(getDevice()->handle, m_vulkan->getSwapChain(), UINT64_MAX,
                                                m_imageAvailableSemaphores[currentFrame], VK_NULL_HANDLE, &imageIndex);

        // 3. Обработка устаревшего свопчейна. Если он устарел, сразу пересоздаем.
        if (result == VK_ERROR_OUT_OF_DATE_KHR) {
//            recreateSwapChain();
            return;
        } else if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR) {
            throw std::runtime_error("Failed to acquire swap chain image!");
        }

        // 4. Проверяем, не занято ли изображение другим кадром.
        if (m_imagesInFlight[imageIndex] != VK_NULL_HANDLE) {
            vkWaitForFences(getDevice()->handle, 1, &m_imagesInFlight[imageIndex], VK_TRUE, UINT64_MAX);
        }
        m_imagesInFlight[imageIndex] = m_inFlightFences[currentFrame];

        // 5. Сбрасываем фенс, который мы только что дождались.
        vkResetFences(getDevice()->handle, 1, &m_inFlightFences[currentFrame]);

        // 6. Сбрасываем командный буфер и записываем команды.
        vkResetCommandBuffer(m_commandBuffers[currentFrame], 0);
        recordCommandBuffer(m_commandBuffers[currentFrame], imageIndex);

        // 7. Отправка команд в очередь.
        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

        VkSemaphore waitSemaphores[] = {m_imageAvailableSemaphores[currentFrame]};
        VkPipelineStageFlags waitStages[] = {VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT};
        submitInfo.waitSemaphoreCount = 1;
        submitInfo.pWaitSemaphores = waitSemaphores;
        submitInfo.pWaitDstStageMask = waitStages;
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &m_commandBuffers[currentFrame];

        // ✅ ИСПРАВЛЕНИЕ: Используем семафор, привязанный к imageIndex.
        VkSemaphore signalSemaphores[] = {m_renderFinishedSemaphores[imageIndex]};
        submitInfo.signalSemaphoreCount = 1;
        submitInfo.pSignalSemaphores = signalSemaphores;

        if (vkQueueSubmit(m_vulkan->getGraphicsQueue(), 1, &submitInfo, m_inFlightFences[currentFrame]) != VK_SUCCESS) {
            throw std::runtime_error("Failed to submit draw command buffer!");
        }

        // 8. Презентация изображения.
        VkPresentInfoKHR presentInfo{};
        presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
        presentInfo.waitSemaphoreCount = 1;
        // ✅ ИСПРАВЛЕНИЕ: Ожидаем семафор, привязанный к imageIndex.
        presentInfo.pWaitSemaphores = signalSemaphores;

        VkSwapchainKHR swapChains[] = {m_vulkan->getSwapChain()};
        presentInfo.swapchainCount = 1;
        presentInfo.pSwapchains = swapChains;
        presentInfo.pImageIndices = &imageIndex;

        result = vkQueuePresentKHR(m_vulkan->getPresentQueue(), &presentInfo);

        // 9. Обработка устаревшего свопчейна после презентации.
        if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR) {
//            recreateSwapChain();
        } else if (result != VK_SUCCESS) {
            throw std::runtime_error("Failed to present swap chain image!");
        }

        // 10. Переходим к следующему кадру.
//        currentFrame = (currentFrame + 1) % MAX_FRAMES_IN_FLIGHT;
        m_frameData->SetCurrentFrameIndex((currentFrame + 1) % m_renderSettingsData->GetMaxFramesInFlight());
    }
*/
//    void VulkanRenderer::addTriangle(const glm::mat4& modelMatrix, const glm::vec3& color) {
//        std::vector<Vertex> vertices = {
//                {{-0.5f, -0.5f, 0.0f}, color},
//                {{ 0.5f, -0.5f, 0.0f}, color},
//                {{ 0.0f,  0.5f, 0.0f}, color}
//        };
//
//        RenderObject newObject{};
//        newObject.modelMatrix = modelMatrix;
//        createVertexBuffer(vertices, newObject.vertexBuffer, newObject.vertexBufferMemory);
//        newObject.vertexCount = static_cast<uint32_t>(vertices.size());
//        m_objectsToRender.push_back(newObject);
//    }

    void VulkanRenderer::createDescriptorSetLayout() {
        VkDescriptorSetLayoutBinding uboLayoutBinding{};
        uboLayoutBinding.binding = 0;
        uboLayoutBinding.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC;
        uboLayoutBinding.descriptorCount = 1;
        uboLayoutBinding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT;
        uboLayoutBinding.pImmutableSamplers = nullptr;

        VkDescriptorSetLayoutCreateInfo layoutInfo{};
        layoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
        layoutInfo.bindingCount = 1;
        layoutInfo.pBindings = &uboLayoutBinding;

        if (vkCreateDescriptorSetLayout(getDevice()->handle, &layoutInfo, nullptr, &m_descriptorSetLayout) != VK_SUCCESS) {
            throw std::runtime_error("failed to create descriptor set layout!");
        }
    }

//    void VulkanRenderer::createDescriptorPool() {
//        VkDescriptorPoolSize poolSize{};
//        poolSize.type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC;
//        poolSize.descriptorCount = static_cast<uint32_t>(m_objectsToRender.size() * 2); // 2 кадра
//
//        VkDescriptorPoolCreateInfo poolInfo{};
//        poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
//        poolInfo.poolSizeCount = 1;
//        poolInfo.pPoolSizes = &poolSize;
//        poolInfo.maxSets = static_cast<uint32_t>(m_objectsToRender.size() * 2); // 2 кадра
//        poolInfo.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
//
//        if (vkCreateDescriptorPool(getDevice()->handle, &poolInfo, nullptr, &m_descriptorPool) != VK_SUCCESS) {
//            throw std::runtime_error("failed to create descriptor pool!");
//        }
//    }

    void VulkanRenderer::BeginFrame() {
        auto currentFrame = m_frameData->GetCurrentFrameIndex();
        _w();

        m_bufferManager->Reset();
        // 1. Ожидаем, пока фенс текущего кадра будет засигнален.
//        auto vulkan = m_diContainer->get<Vulkan>();

        vkWaitForFences(getDevice()->handle, 1, &m_inFlightFences[currentFrame], VK_TRUE, UINT64_MAX);

        uint32_t imageIndex;
        // 2. Получаем индекс следующего доступного изображения из свопчейна.
        VkResult result = _w(vkAcquireNextImageKHR(getDevice()->handle, m_vulkan->getSwapChain(), UINT64_MAX,
                                                m_imageAvailableSemaphores[currentFrame], VK_NULL_HANDLE, &imageIndex));

        // 3. Обработка устаревшего свопчейна. Если он устарел, сразу пересоздаем.
        if (result == VK_ERROR_OUT_OF_DATE_KHR) {
//            recreateSwapChain();
            return;
        } else if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR) {
            throw std::runtime_error("Failed to acquire swap chain image!");
        }

        // 4. Проверяем, не занято ли изображение другим кадром.
        if (m_imagesInFlight[imageIndex] != VK_NULL_HANDLE) {
            _w(vkWaitForFences(getDevice()->handle, 1, &m_imagesInFlight[imageIndex], VK_TRUE, UINT64_MAX));
        }

        m_imagesInFlight[imageIndex] = m_inFlightFences[currentFrame];

        // 5. Сбрасываем фенс, который мы только что дождались.
        _w(vkResetFences(getDevice()->handle, 1, &m_inFlightFences[currentFrame]));

        // 6. Сбрасываем командный буфер и записываем команды.
        _w(vkResetCommandBuffer(m_commandBuffers[currentFrame], 0));

        m_frameData->SetCurrentImageIndex(imageIndex);
        m_currentCommandBuffer = &m_commandBuffers[currentFrame];

        _w(BeginRecordCommandBuffer());
        // _w(BeginRenderPass(*m_currentCommandBuffer));
    }

    void VulkanRenderer::EndFrame() {
        // EndRenderPass(*m_currentCommandBuffer);
        EndRecordCommandBuffer(*m_currentCommandBuffer);
        uint32_t currentFrame = m_frameData->GetCurrentFrameIndex();
        uint32_t imageIndex = m_frameData->GetCurrentImageIndex();

        // 7. Отправка команд в очередь.
        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

        VkSemaphore waitSemaphores[] = {m_imageAvailableSemaphores[currentFrame]};
        VkPipelineStageFlags waitStages[] = {VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT};
        submitInfo.waitSemaphoreCount = 1;
        submitInfo.pWaitSemaphores = waitSemaphores;
        submitInfo.pWaitDstStageMask = waitStages;
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &m_commandBuffers[currentFrame];

        // ✅ ИСПРАВЛЕНИЕ: Используем семафор, привязанный к imageIndex.
        VkSemaphore signalSemaphores[] = {m_renderFinishedSemaphores[imageIndex]};
        submitInfo.signalSemaphoreCount = 1;
        submitInfo.pSignalSemaphores = signalSemaphores;

        if (vkQueueSubmit(getGraphicsQueue()->handle, 1, &submitInfo, m_inFlightFences[currentFrame]) != VK_SUCCESS) {
            throw std::runtime_error("Failed to submit draw command buffer!");
        }

        // 8. Презентация изображения.
        VkPresentInfoKHR presentInfo{};
        presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
        presentInfo.waitSemaphoreCount = 1;
        // ✅ ИСПРАВЛЕНИЕ: Ожидаем семафор, привязанный к imageIndex.
        presentInfo.pWaitSemaphores = signalSemaphores;

        VkSwapchainKHR swapChains[] = {m_vulkan->getSwapChain()};
        presentInfo.swapchainCount = 1;
        presentInfo.pSwapchains = swapChains;
        presentInfo.pImageIndices = &imageIndex;

        VkResult result = vkQueuePresentKHR(getPresentQueue()->handle, &presentInfo);

        // 9. Обработка устаревшего свопчейна после презентации.
        if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR) {
//            recreateSwapChain();
        } else if (result != VK_SUCCESS) {
            throw std::runtime_error("Failed to present swap chain image!");
        }

        // 10. Переходим к следующему кадру.
//        m_currentFrame = (m_currentFrame + 1) % MAX_FRAMES_IN_FLIGHT;
        m_frameData->SetCurrentFrameIndex((currentFrame + 1) % m_renderSettingsData->GetMaxFramesInFlight());
    }

    void VulkanRenderer::BeginRecordCommandBuffer() {
        VkCommandBufferBeginInfo beginInfo{};
        beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

        // Получаем текущий буфер команд
        VkCommandBuffer commandBuffer = m_commandBuffers[m_frameData->GetCurrentFrameIndex()];

        // Начинаем запись команд
        if (vkBeginCommandBuffer(commandBuffer, &beginInfo) != VK_SUCCESS) {
            throw std::runtime_error("failed to begin recording command buffer!");
        }
    }
    void VulkanRenderer::BeginRenderPass(VkCommandBuffer commandBuffer) {
        _w();
        // 1. Инициализируем VkRenderPassBeginInfo
        VkRenderPassBeginInfo renderPassInfo{};
        renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        _w();

        // ✅ Используем текущий Render Pass и Framebuffer
        renderPassInfo.renderPass = m_renderPass;
        renderPassInfo.framebuffer = m_swapChainFramebuffers[m_frameData->GetCurrentImageIndex()];
        _w();

        // 2. Указываем область рендеринга
        renderPassInfo.renderArea.offset = {0, 0};
        renderPassInfo.renderArea.extent = m_vulkan->getSwapChainExtent()->handle;
        _w();

        // 3. Настраиваем значения для очистки буферов
        std::array<VkClearValue, 2> clearValues{};
        // Значение для очистки буфера цвета
        clearValues[0].color = {{0.0f, 0.0f, 0.0f, 1.0f}};
        // Значение для очистки буфера глубины
        clearValues[1].depthStencil = {1.0f, 0};
        _w();

        renderPassInfo.clearValueCount = static_cast<uint32_t>(clearValues.size());
        renderPassInfo.pClearValues = clearValues.data();
        _w();

        // 4. Вызываем vkCmdBeginRenderPass
        vkCmdBeginRenderPass(commandBuffer, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);
        _w();

    }
    void VulkanRenderer::EndRenderPass(VkCommandBuffer commandBuffer) {
        vkCmdEndRenderPass(commandBuffer);
    }

    void VulkanRenderer::EndRecordCommandBuffer(VkCommandBuffer commandBuffer) {
        if (vkEndCommandBuffer(commandBuffer) != VK_SUCCESS) {
            throw std::runtime_error("failed to record command buffer!");
        }
    }
/*
    void VulkanRenderer::recordCommandBuffer(VkCommandBuffer commandBuffer, uint32_t imageIndex) {
        VkCommandBufferBeginInfo beginInfo{};
        beginInfo.flags = 0;
        beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        beginInfo.pInheritanceInfo = nullptr;
        if (vkBeginCommandBuffer(commandBuffer, &beginInfo) != VK_SUCCESS) {
            throw std::runtime_error("failed to begin recording command buffer!");
        }

//        VkBuffer currentUboBuffer = m_vulkanBufferManager->GetUboBuffer(m_currentFrame);
//        m_materialManager->UpdateDescriptorSets(currentUboBuffer, m_currentFrame);

        VkRenderPassBeginInfo renderPassInfo{};
        renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        renderPassInfo.renderPass = m_renderPass;
        renderPassInfo.framebuffer = m_swapChainFramebuffers[imageIndex];
        renderPassInfo.renderArea.offset = {0, 0};
        renderPassInfo.renderArea.extent = m_vulkan->getSwapChainExtent();
        std::array<VkClearValue, 2> clearValues{};
        clearValues[0].color = {{0.0f, 0.0f, 0.0f, 1.0f}}; // Черный
        clearValues[1].depthStencil = {1.0f, 0}; // Максимальная глубина
        renderPassInfo.clearValueCount = static_cast<uint32_t>(clearValues.size());
        renderPassInfo.pClearValues = clearValues.data();
        vkCmdBeginRenderPass(commandBuffer, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);


        // ✅ ДОБАВЬТЕ ЭТОТ КОД СЮДА:
        // 1. Установка области видимости (Viewport)
        VkViewport viewport{};
        viewport.x = 0.0f;
        viewport.y = 0.0f;
        viewport.width = (float)m_vulkan->getSwapChainExtent().width;
        viewport.height = (float)m_vulkan->getSwapChainExtent().height;
        viewport.minDepth = 0.0f;
        viewport.maxDepth = 1.0f;
        vkCmdSetViewport(commandBuffer, 0, 1, &viewport);

        // 2. Установка области отсечения (Scissor)
        VkRect2D scissor{};
        scissor.offset = {0, 0};
        scissor.extent = m_vulkan->getSwapChainExtent();
        vkCmdSetScissor(commandBuffer, 0, 1, &scissor);

//        vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, m_graphicsPipeline);

//        RenderGraphContext context = {
//                .commandBuffer = commandBuffer,
//                .renderer = this // Передаем указатель на текущий VulkanRenderer
//        };
//        m_renderGraph.CompileAndExecute(context);

//        // ИТЕРИРУЕМСЯ ПО ВСЕМ ОБЪЕКТАМ И РИСУЕМ КАЖДЫЙ
//        for (size_t i = 0; i < m_objectsToRender.size(); ++i) {
//            const auto& obj = m_objectsToRender[i];
//
//            // Получаем доступный буфер
//            VkBuffer uboBuffer;
//            void* mappedData = m_vulkanBufferManager->GetAvailableUniformBufferMapped(uboBuffer);
//            memcpy(mappedData, &obj.modelMatrix, sizeof(glm::mat4));
//
//            // ✅ UPDATE: We now just update the descriptor set we allocated at the start
//            VkDescriptorBufferInfo bufferInfo{};
//            bufferInfo.buffer = uboBuffer;
//            bufferInfo.offset = 0;
//            bufferInfo.range = sizeof(UniformBufferObject);
//
//            VkWriteDescriptorSet descriptorWrite{};
//            descriptorWrite.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
//            descriptorWrite.dstSet = m_descriptorSets[i]; // ✅ BIND the pre-allocated descriptor set
//            descriptorWrite.dstBinding = 0;
//            descriptorWrite.dstArrayElement = 0;
//            descriptorWrite.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
//            descriptorWrite.descriptorCount = 1;
//            descriptorWrite.pBufferInfo = &bufferInfo;
//
//            vkUpdateDescriptorSets(getDevice()->handle, 1, &descriptorWrite, 0, nullptr);
//
//            // Привязка дескрипторного набора
//            vkCmdBindDescriptorSets(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, m_pipelineLayout, 0, 1, &m_descriptorSets[i], 0, nullptr);
//
//            // Привязка вершинного буфера
//            VkBuffer vertexBuffers[] = {obj.vertexBuffer};
//            VkDeviceSize offsets[] = {0};
//            vkCmdBindVertexBuffers(commandBuffer, 0, 1, vertexBuffers, offsets);
//
//            vkCmdDraw(commandBuffer, obj.vertexCount, 1, 0, 0);
//        }

        vkCmdEndRenderPass(commandBuffer);
        if (vkEndCommandBuffer(commandBuffer) != VK_SUCCESS) {
            throw std::runtime_error("failed to record command buffer!");
        }
    }
*/
    void VulkanRenderer::createCommandBuffers() {
        m_commandBuffers.resize(m_vulkan->getSwapChainImageViews().size());
        VkCommandBufferAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        allocInfo.commandPool = getCommandPool()->handle;
        allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        allocInfo.commandBufferCount = (uint32_t)m_commandBuffers.size();
        if (vkAllocateCommandBuffers(getDevice()->handle, &allocInfo, m_commandBuffers.data()) != VK_SUCCESS) {
            throw std::runtime_error("failed to allocate command buffers!");
        }
    }

// VulkanRenderer.cpp

// ... (другие методы)
/*
    void VulkanRenderer::createRenderPass() {
        // 1. Описание аттачментов (attachments)
        std::array<VkAttachmentDescription, 2> attachments{};

        // Аттачмент для цвета (изображение из swap chain)
        attachments[0].format = m_vulkan->getSwapChainImageFormat();
        attachments[0].samples = VK_SAMPLE_COUNT_1_BIT;
        attachments[0].loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR; // Очищаем буфер перед рендерингом
        attachments[0].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        attachments[0].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        attachments[0].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        attachments[0].initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        attachments[0].finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR; // Переход к макету для презентации

        // Аттачмент для глубины
        attachments[1].format = m_vulkan->findDepthFormat(); // Убедитесь, что эта функция возвращает правильный формат
        attachments[1].samples = VK_SAMPLE_COUNT_1_BIT;
        attachments[1].loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR; // Очищаем буфер глубины
        attachments[1].storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        attachments[1].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        attachments[1].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        attachments[1].initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        attachments[1].finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;


        // 2. Описание подпроходов (subpasses)

        // Ссылка на аттачмент цвета для 3D
        VkAttachmentReference colorAttachmentRef{};
        colorAttachmentRef.attachment = 0;
        colorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

        // Ссылка на аттачмент глубины для 3D
        VkAttachmentReference depthAttachmentRef{};
        depthAttachmentRef.attachment = 1;
        depthAttachmentRef.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

        std::array<VkSubpassDescription, 2> subpassDescriptions{};

        // Подпроход 0: 3D-сцена
        subpassDescriptions[0].pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
        subpassDescriptions[0].colorAttachmentCount = 1;
        subpassDescriptions[0].pColorAttachments = &colorAttachmentRef;
        subpassDescriptions[0].pDepthStencilAttachment = &depthAttachmentRef;

        // Ссылка на аттачмент цвета для UI (как входной аттачмент)
        VkAttachmentReference inputAttachmentRef{};
        inputAttachmentRef.attachment = 0; // Ссылка на тот же аттачмент цвета
        inputAttachmentRef.layout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL; // Или VK_IMAGE_LAYOUT_GENERAL

        // Подпроход 1: UI
        subpassDescriptions[1].pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
        subpassDescriptions[1].colorAttachmentCount = 1;
        subpassDescriptions[1].pColorAttachments = &colorAttachmentRef;
        // Для UI не нужна проверка глубины, поэтому аттачмент глубины не используется
        subpassDescriptions[1].pDepthStencilAttachment = VK_NULL_HANDLE;
        subpassDescriptions[1].inputAttachmentCount = 1;
        subpassDescriptions[1].pInputAttachments = &inputAttachmentRef;


        // 3. Зависимости подпроходов (subpass dependencies)

        std::array<VkSubpassDependency, 2> dependencies{};

        // Зависимость 1: Переход от внешнего рендера к первому подпроходу (3D)
        dependencies[0].srcSubpass = VK_SUBPASS_EXTERNAL;
        dependencies[0].dstSubpass = 0;
        dependencies[0].srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
        dependencies[0].dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
        dependencies[0].srcAccessMask = 0;
        dependencies[0].dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;

        // Зависимость 2: Переход от первого подпрохода (3D) ко второму (UI)
        dependencies[1].srcSubpass = 0;
        dependencies[1].dstSubpass = 1;
        dependencies[1].srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        dependencies[1].dstStageMask = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
        dependencies[1].srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
        dependencies[1].dstAccessMask = VK_ACCESS_INPUT_ATTACHMENT_READ_BIT; // Input для UI


        // 4. Создание Render Pass
        VkRenderPassCreateInfo renderPassInfo{};
        renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
        renderPassInfo.attachmentCount = static_cast<uint32_t>(attachments.size());
        renderPassInfo.pAttachments = attachments.data();
        renderPassInfo.subpassCount = static_cast<uint32_t>(subpassDescriptions.size());
        renderPassInfo.pSubpasses = subpassDescriptions.data();
        renderPassInfo.dependencyCount = static_cast<uint32_t>(dependencies.size());
        renderPassInfo.pDependencies = dependencies.data();

        if (vkCreateRenderPass(getDevice()->handle, &renderPassInfo, nullptr, &m_renderPass) != VK_SUCCESS) {
            throw std::runtime_error("failed to create render pass!");
        }
    }
*/

    void VulkanRenderer::createRenderPass() {
        // Этот RenderPass будет использоваться ТОЛЬКО для создания пайплайнов,
        // чтобы они были совместимы с теми, что генерирует граф.
        // Он должен описывать наиболее "типичную" структуру.

        VkAttachmentDescription colorAttachment{};
        colorAttachment.format = m_vulkan->getSwapChainImageFormat();
        colorAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
        colorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        colorAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        colorAttachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

        VkAttachmentReference colorAttachmentRef{};
        colorAttachmentRef.attachment = 0;
        colorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

        VkSubpassDescription subpass{};
        subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
        subpass.colorAttachmentCount = 1;
        subpass.pColorAttachments = &colorAttachmentRef;

        VkRenderPassCreateInfo renderPassInfo{};
        renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
        renderPassInfo.attachmentCount = 1;
        renderPassInfo.pAttachments = &colorAttachment;
        renderPassInfo.subpassCount = 1;
        renderPassInfo.pSubpasses = &subpass;

        if (vkCreateRenderPass(getDevice()->handle, &renderPassInfo, nullptr, &m_renderPass) != VK_SUCCESS) {
            throw std::runtime_error("failed to create compatible render pass!");
        }
    }

    void VulkanRenderer::createDepthResources() {
        VkFormat depthFormat = m_vulkan->findDepthFormat(); // Ищем подходящий формат глубины

        m_depthImage = std::make_shared<Wu::DI::OpaqueHandle<VkImage>>();
        m_depthImageMemory = std::make_shared<Wu::DI::OpaqueHandle<VkDeviceMemory>>();
        m_depthImageView = std::make_shared<Wu::DI::OpaqueHandle<VkImageView>>();

        m_vulkan->createImage(m_vulkan->getSwapChainExtent()->handle.width,
                              m_vulkan->getSwapChainExtent()->handle.height,
                              depthFormat,
                              VK_IMAGE_TILING_OPTIMAL,
//                              VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT,//
                              VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
                              VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
                              m_depthImage->handle,
                              m_depthImageMemory->handle);

        m_depthImageView->handle = m_vulkan->createImageView(
                m_depthImage->handle,
                depthFormat,
                VK_IMAGE_ASPECT_DEPTH_BIT);
    }

    std::shared_ptr<const Wu::DI::OpaqueHandle<VkImageView>> VulkanRenderer::getDepthImageView() const {
        return m_depthImageView;
    }

    void VulkanRenderer::createFramebuffers() {
        m_swapChainFramebuffers.resize(m_vulkan->getSwapChainImageViews().size());

        VkImageView depthImageView = getDepthImageView()->handle;


        for (size_t i = 0; i < m_vulkan->getSwapChainImageViews().size(); i++) {
//            std::array<VkImageView, 1> attachments = {
//                    m_vulkan->getSwapChainImageViews()[i]
//            };
            std::array<VkImageView, 2> attachments = {
                    m_vulkan->getSwapChainImageViews()[i],
                    depthImageView // ✅ Добавляем аттачмент глубины
            };

            VkFramebufferCreateInfo framebufferInfo{};
            framebufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
            framebufferInfo.renderPass = m_renderPass;
            framebufferInfo.attachmentCount = static_cast<uint32_t>(attachments.size());
            framebufferInfo.pAttachments = attachments.data();
            framebufferInfo.width = m_vulkan->getSwapChainExtent()->handle.width;
            framebufferInfo.height = m_vulkan->getSwapChainExtent()->handle.height;
            framebufferInfo.layers = 1;

            if (vkCreateFramebuffer(getDevice()->handle, &framebufferInfo, nullptr, &m_swapChainFramebuffers[i]) != VK_SUCCESS) {
                throw std::runtime_error("failed to create framebuffer!");
            }
        }
    }

    void VulkanRenderer::createVertexBuffer(const std::vector<Vertex>& vertices, VkBuffer& vertexBuffer, VkDeviceMemory& vertexBufferMemory) {
        VkDeviceSize bufferSize = sizeof(vertices[0]) * vertices.size();

        // Создаем временный (staging) буфер
        VkBuffer stagingBuffer;
        VkDeviceMemory stagingBufferMemory;
        m_bufferManager->createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, stagingBuffer, stagingBufferMemory);

        void* data;
        vkMapMemory(getDevice()->handle, stagingBufferMemory, 0, bufferSize, 0, &data);
        memcpy(data, vertices.data(), (size_t)bufferSize);
        vkUnmapMemory(getDevice()->handle, stagingBufferMemory);

        // Создаем финальный вершинный буфер
        m_bufferManager->createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, vertexBuffer, vertexBufferMemory);

        // Копируем данные из временного буфера
        m_bufferManager->copyBuffer(stagingBuffer, vertexBuffer, bufferSize);

        vkDestroyBuffer(getDevice()->handle, stagingBuffer, nullptr);
        vkFreeMemory(getDevice()->handle, stagingBufferMemory, nullptr);
    }

    void VulkanRenderer::createSyncObjects() {
        m_imageAvailableSemaphores.resize(MAX_FRAMES_IN_FLIGHT);
        m_inFlightFences.resize(MAX_FRAMES_IN_FLIGHT);

        // ✅ ИСПРАВЛЕНИЕ: Используем размер свопчейн-изображений для семафоров рендеринга.
        m_renderFinishedSemaphores.resize(m_vulkan->getSwapChainImages().size());

        m_imagesInFlight.resize(m_vulkan->getSwapChainImages().size(), VK_NULL_HANDLE);

        VkSemaphoreCreateInfo semaphoreInfo{};
        semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

        VkFenceCreateInfo fenceInfo{};
        fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

        // Создаем семафоры и фенсы
        for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
            if (vkCreateSemaphore(getDevice()->handle, &semaphoreInfo, nullptr, &m_imageAvailableSemaphores[i]) != VK_SUCCESS ||
                vkCreateFence(getDevice()->handle, &fenceInfo, nullptr, &m_inFlightFences[i]) != VK_SUCCESS) {
                throw std::runtime_error("Failed to create synchronization objects!");
            }
        }

        // ✅ Создаем семафоры для каждого изображения
        for (size_t i = 0; i < m_vulkan->getSwapChainImages().size(); i++) {
            if (vkCreateSemaphore(getDevice()->handle, &semaphoreInfo, nullptr, &m_renderFinishedSemaphores[i]) != VK_SUCCESS) {
                throw std::runtime_error("Failed to create render finished semaphore for image!");
            }
        }
    }

}