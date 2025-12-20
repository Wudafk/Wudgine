#include "Wudgine.Render.Vulkan/Texture/VulkanTextureManager.hpp"
#include <stdexcept>
#include "Debug/Debug.hpp"
#include <cstring>
#include "stb_image.h" // Сторонняя библиотека для загрузки изображений
#include "Wudgine.Asset.Texture/Types/TextureAsset.hpp"
#include "Wudgine.Asset/AssetRegistry.hpp"
#include "Wudgine.Render.Vulkan/VulkanUtils.hpp" // Вспомогательные функции
#include "Wudgine.Render.Vulkan/Buffer/VulkanBufferManager.hpp" // Вспомогательные функции

namespace Wudgine::Render::Vulkan {

    VulkanTextureManager::VulkanTextureManager(
            std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice>> device,
            std::shared_ptr<Wu::DI::OpaqueHandle<VkPhysicalDevice>> physicalDevice,
            std::shared_ptr<Wudgine::Render::Vulkan::GraphicsQueueOpaqueHandle<VkQueue>> graphicsQueue,
            std::shared_ptr<Wu::DI::OpaqueHandle<VkCommandPool>> commandPool,
            std::shared_ptr<AssetRegistry> assetRegistry,
            std::shared_ptr<VulkanBufferManager> bufferManager
    ) :
            m_device(device),
            m_physicalDevice(physicalDevice),
            m_graphicsQueue(graphicsQueue),
            m_commandPool(commandPool),
            m_assetRegistry(assetRegistry),
            m_bufferManager(bufferManager) {
    }

    VulkanTextureManager::~VulkanTextureManager() {
        for (auto const &[guid, data]: m_textureCache) {
            vkDestroySampler((m_device->handle), data.sampler, nullptr);
            vkDestroyImageView(m_device->handle, data.imageView, nullptr);
            vkDestroyImage(m_device->handle, data.image, nullptr);
            vkFreeMemory(m_device->handle, data.imageMemory, nullptr);
        }
    }

    VkFormat VulkanTextureManager::ConvertToVkFormat(Asset::Texture::TextureAsset::Format localFormat) {
        auto vkFormat = VK_FORMAT_R8G8B8A8_SRGB;
        if (localFormat == Asset::Texture::TextureAsset::B8G8R8A8_UNORM) {
            vkFormat = VK_FORMAT_B8G8R8A8_UNORM;
        }
        return vkFormat;
    }

    Asset::Texture::TextureAsset::Format VulkanTextureManager::ConvertToLocalFormat(VkFormat vkFormat) {
        auto localFormat = Asset::Texture::TextureAsset::R8G8B8A8_SRGB;
        if (vkFormat == VK_FORMAT_B8G8R8A8_UNORM) {
            localFormat = Asset::Texture::TextureAsset::B8G8R8A8_UNORM;
        }
        return localFormat;
    }

    void VulkanTextureManager::PrepareTexture(std::shared_ptr<const Asset::Texture::TextureAsset> textureAsset) {
        _w();

        DEBUG::Log("1 [PrepareTexture] = " + textureAsset->getId().GetGUID().ToString());

        // auto textureFormat = VK_FORMAT_R8G8B8A8_SRGB;
        // if (textureAsset->format == Asset::Texture::TextureAsset::B8G8R8A8_UNORM) {
        //     textureFormat = VK_FORMAT_B8G8R8A8_UNORM;//VK_FORMAT_B8G8R8A8_UNORM;
        // }
        auto textureFormat = ConvertToVkFormat(textureAsset->format);

        auto guid = textureAsset->id.GetGUID();
        if (m_textureCache.find(guid) != m_textureCache.end()) {
            return; // Текстура уже загружена
        }
        DEBUG::Log("2 [PrepareTexture] = " + textureAsset->getId().GetGUID().ToString());

        int texWidth, texHeight, texChannels;
        const auto &textureData = textureAsset->GetData();
        stbi_uc *pixels = stbi_load_from_memory(reinterpret_cast<const stbi_uc *>(textureData.data()),
                                                textureData.size(), &texWidth, &texHeight, &texChannels,
                                                STBI_rgb_alpha);
        DEBUG::Log("3 [PrepareTexture] = " + textureAsset->getId().GetGUID().ToString());

        VkDeviceSize imageSize = texWidth * texHeight * 4; // 4 байта на пиксель (RGBA)

        if (!pixels) {
            DEBUG::Error("Failed to load texture image from file: " + textureAsset->GetPath());
            return;
        }
        DEBUG::Log("4 [PrepareTexture] = " + textureAsset->getId().GetGUID().ToString());

        // 1. Создание буфера-посредника (staging buffer) с помощью VulkanBufferManager
        // Этот буфер будет использоваться для временного хранения данных текстуры.
        VkBuffer stagingBuffer;
        VkDeviceMemory stagingBufferMemory;
        m_bufferManager->createBuffer(
                imageSize,
                VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                stagingBuffer,
                stagingBufferMemory
        );

        // 2. Копирование данных пикселей в staging buffer
        void *data;
        vkMapMemory(m_device->handle, stagingBufferMemory, 0, imageSize, 0, &data);
//        const void* source = static_cast<const void*>(pixels);
//        memcpy(data, source, static_cast<size_t>(imageSize));
        memcpy(data, pixels, static_cast<size_t>(imageSize));
        vkUnmapMemory(m_device->handle, stagingBufferMemory);
        stbi_image_free(pixels);

        // 3. Создание целевого изображения (image) на GPU
        // Используем `VulkanUtils::CreateImage` как вспомогательный метод.
        VkImage image;
        VkDeviceMemory imageMemory;
//        void VulkanTextureManager::CreateImage(uint32_t width, uint32_t height, VkFormat format, VkImageTiling tiling, VkImageUsageFlags usage, VkMemoryPropertyFlags properties, VkImage &image, VkDeviceMemory &imageMemory) {

        this->CreateImage(
                static_cast<uint32_t>(texWidth), static_cast<uint32_t>(texHeight),
                textureFormat,
                VK_IMAGE_TILING_OPTIMAL,
                VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
                VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
                image, imageMemory
        );

        VkCommandBuffer commandBuffer = m_bufferManager->BeginSingleTimeCommands();

        // 4. Переход в нужный layout
        this->TransitionImageLayout(
                commandBuffer,
                image,
                textureFormat,
                VK_IMAGE_LAYOUT_UNDEFINED,
                VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL
        );

        // 5. Копирование данных из staging buffer в image
        this->CopyBufferToImage(
                stagingBuffer,
                image,
                static_cast<uint32_t>(texWidth),
                static_cast<uint32_t>(texHeight)
        );

        // 6. Переход в финальный layout для шейдеров
        this->TransitionImageLayout(
                commandBuffer,
                image,
                textureFormat,
                VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL
        );

        // 7. Создание Image View и Sampler
        VkImageView imageView = CreateImageView(
                m_device->handle, image, textureFormat, VK_IMAGE_ASPECT_COLOR_BIT
        );
        VkSampler sampler = CreateSampler(m_device->handle);

        // 8. Сохранение ресурсов в кэше
        m_textureCache[guid] = {image, imageMemory, imageView, sampler};

        // 7. Завершаем и отправляем команду на выполнение, используя VulkanBufferManager
        m_bufferManager->EndSingleTimeCommands(commandBuffer);

        // 9. Очистка временного staging буфера
        // Используем VulkanBufferManager для очистки, чтобы избежать утечек памяти.
        m_bufferManager->DestroyBuffer(stagingBuffer, stagingBufferMemory);

        DEBUG::Log("9 [PrepareTexture] = " + textureAsset->getId().GetGUID().ToString());
    }

    void VulkanTextureManager::AllocateRuntimeResources(TextureId id, uint32_t width, uint32_t height, VkFormat format) {
        auto guid = id.GetGUID();

        // 1. Создание самого изображения
        VkImage image;
        VkDeviceMemory imageMemory;
        this->CreateImage(
            width, height, format,
            VK_IMAGE_TILING_OPTIMAL,
            VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
            VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
            image, imageMemory
        );

        // 2. Исправленный переход лейаута
        // Используем двухступенчатый переход, так как эти пути уже прописаны в TransitionImageLayout
        VkCommandBuffer commandBuffer = m_bufferManager->BeginSingleTimeCommands();

        // Шаг А: UNDEFINED -> TRANSFER_DST_OPTIMAL (Поддерживается в строках 377-382)
        this->TransitionImageLayout(
            commandBuffer, image, format,
            VK_IMAGE_LAYOUT_UNDEFINED,
            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL
        );

        // Шаг Б: TRANSFER_DST_OPTIMAL -> SHADER_READ_ONLY_OPTIMAL (Поддерживается в строках 383-388)
        this->TransitionImageLayout(
            commandBuffer, image, format,
            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL
        );

        m_bufferManager->EndSingleTimeCommands(commandBuffer);

        // 3. Создание View и Sampler
        VkImageView imageView = CreateImageView(m_device->handle, image, format, VK_IMAGE_ASPECT_COLOR_BIT);
        VkSampler sampler = CreateSampler(m_device->handle);

        // 4. Сохранение в кэш
        m_textureCache[guid] = {image, imageMemory, imageView, sampler};
    }

    Wudgine::Asset::Texture::TextureId VulkanTextureManager::CreateRuntimeTexture(int width, int height, const std::string &prefix) {
        // 1. Создаем GUID
        auto guid = Wudgine::Asset::AssetGUID::Generate(prefix); // Добавь такой метод в GUID
        Wudgine::Asset::Texture::TextureId id(guid);

        // 2. Создаем сам ассет (как в твоем TextureAsset.hpp)
        auto asset = std::make_shared<Wudgine::Asset::Texture::TextureAsset>(guid);
        // asset->format = Wudgine::Asset::Texture::TextureAsset::B8G8R8A8_UNORM; // Формат Ultralight
        asset->format = Wudgine::Asset::Texture::TextureAsset::B8G8R8A8_UNORM; // Формат Ultralight

        auto textureFormat = ConvertToVkFormat(asset->format);

        // 3. Регистрируем в глобальном реестре (чтобы другие системы его видели)
        m_assetRegistry->Add(guid, asset);

        // 4. СРАЗУ выделяем память в Вулкане (VkImage, VkDeviceMemory)
        // Тебе нужно вызвать внутри своего менеджера те же функции,
        // что вызываются при загрузке из файла, но с пустыми данными.
        this->AllocateRuntimeResources(id, width, height, textureFormat);

        return id;
    }

    void VulkanTextureManager::UpdateTextureBuffer(TextureId textureId,
                                                   const void *buffer,
                                                   int width,
                                                   int height) {
        _w();
        // std::cout << "Buffer first pixels: " << (int)((char*)buffer)[0] << std::endl;

        if (width <= 0 || height <= 0 || buffer == nullptr) return;

        auto textureData = m_textureCache.find(textureId.GetGUID());
        if (textureData == m_textureCache.end()) {
            DEBUG::Error("Texture not found for updating: " + textureId.GetGUID().ToString());
            return;
        }

        auto textureAsset = m_assetRegistry->Get<TextureAsset>(textureId.GetGUID());

        auto textureFormat = ConvertToVkFormat(textureAsset->format);
        // auto textureFormat = VK_FORMAT_B8G8R8A8_UNORM;

        if (textureData->second.width != width || textureData->second.height != height) {
            // 1. Получаем старые данные
            auto& oldData = textureData->second;

            // 2. Явно удаляем старые объекты Vulkan
            vkDestroySampler(m_device->handle, oldData.sampler, nullptr);
            vkDestroyImageView(m_device->handle, oldData.imageView, nullptr);
            vkDestroyImage(m_device->handle, oldData.image, nullptr);
            vkFreeMemory(m_device->handle, oldData.imageMemory, nullptr);

            // 3. Теперь можно выделять новые
            AllocateRuntimeResources(textureId, width, height, textureFormat);
            textureData = m_textureCache.find(textureId.GetGUID());

            // // Тут нужно вызвать AllocateRuntimeResources заново для этого ID
            // AllocateRuntimeResources(textureId, width, height, VK_FORMAT_B8G8R8A8_UNORM);
            // textureData = m_textureCache.find(textureId.GetGUID());
        }

//         auto textureFormat = VK_FORMAT_R8G8B8A8_SRGB;
//         if (textureAsset->format == Asset::Texture::TextureAsset::B8G8R8A8_UNORM) {
//             textureFormat = VK_FORMAT_B8G8R8A8_UNORM;
// //        }
        _w();

        // 1. Создаем промежуточный буфер (staging buffer)
        VkDeviceSize imageSize = static_cast<VkDeviceSize>(width * height * 4); // 4 байта на пиксель (RGBA)
        VkBuffer stagingBuffer;
        VkDeviceMemory stagingBufferMemory;
        _w();

        m_bufferManager->createBuffer(
                imageSize,
                VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                stagingBuffer,
                stagingBufferMemory
        );
        _w();

        // 2. Копируем данные из входного буфера в промежуточный
        void* data;
        vkMapMemory(m_device->handle, stagingBufferMemory, 0, imageSize, 0, &data);
        memcpy(data, buffer, static_cast<size_t>(imageSize));
        vkUnmapMemory(m_device->handle, stagingBufferMemory);
        _w();

        // 3. Начинаем одноразовую команду, используя VulkanBufferManager
        VkCommandBuffer commandBuffer = m_bufferManager->BeginSingleTimeCommands();
        _w();

        // 4. Переводим текстуру в лейаут для копирования
        // Используем VulkanTextureManager::TransitionImageLayout
        TransitionImageLayout(
                commandBuffer,
                textureData->second.image,
                textureFormat,//VK_FORMAT_R8G8B8A8_SRGB,
                VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL
        );
        _w();

        // 5. Копируем данные из буфера в изображение
        VkBufferImageCopy region{};
        region.bufferOffset = 0;
        region.bufferRowLength = 0;
        region.bufferImageHeight = 0;
        region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        region.imageSubresource.mipLevel = 0;
        region.imageSubresource.baseArrayLayer = 0;
        region.imageSubresource.layerCount = 1;
        region.imageOffset = {0, 0, 0};
        region.imageExtent = {static_cast<uint32_t>(width), static_cast<uint32_t>(height), 1};
        _w();

        vkCmdCopyBufferToImage(
                commandBuffer,
                stagingBuffer,
                textureData->second.image,
                VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                1,
                &region
        );
        _w();

        // 6. Переводим текстуру обратно в лейаут для чтения шейдером
        // Используем VulkanTextureManager::TransitionImageLayout
        TransitionImageLayout(
                commandBuffer,
                textureData->second.image,
                textureFormat,//VK_FORMAT_R8G8B8A8_SRGB,
                VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL
        );
        _w();

        // 7. Завершаем и отправляем команду на выполнение, используя VulkanBufferManager
        m_bufferManager->EndSingleTimeCommands(commandBuffer);
        _w();

        // 8. Очищаем временный буфер, используя VulkanBufferManager
        m_bufferManager->DestroyBuffer(stagingBuffer, stagingBufferMemory);
    }

    VkImageView VulkanTextureManager::GetImageView(const TextureId &id) const {
        _w();
        auto it = _w(m_textureCache.find(id.GetGUID()));
        _w();

        if (it == m_textureCache.end()) {
            _w();

            DEBUG_FATAL_ERROR("Texture not found in cache: " + id.GetGUID().ToString(), VK_NULL_HANDLE);
        }
        _w();

        return it->second.imageView;
    }

    VkSampler VulkanTextureManager::GetSampler(const TextureId &id) const {
        auto it = m_textureCache.find(id.GetGUID());
        if (it == m_textureCache.end()) {
            DEBUG_FATAL_ERROR("Texture not found in cache: " + id.GetGUID().ToString(), VK_NULL_HANDLE);
        }
        return it->second.sampler;
    }

    // Вспомогательные методы (частично реализованы в VulkanUtils)


    // Начало одноразовых команд
    VkCommandBuffer VulkanTextureManager::BeginSingleTimeCommands() {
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

    // Завершение одноразовых команд
    void VulkanTextureManager::EndSingleTimeCommands(VkCommandBuffer commandBuffer) {
        vkEndCommandBuffer(commandBuffer);

        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &commandBuffer;

        vkQueueSubmit(m_graphicsQueue->handle, 1, &submitInfo, VK_NULL_HANDLE);
        vkQueueWaitIdle(m_graphicsQueue->handle);

        vkFreeCommandBuffers(m_device->handle, m_commandPool->handle, 1, &commandBuffer);
    }

    // Переход лейаута изображения
    void VulkanTextureManager::TransitionImageLayout(VkCommandBuffer commandBuffer, VkImage image, VkFormat format, VkImageLayout oldLayout,
                                                     VkImageLayout newLayout) {
        _w();

        VkImageMemoryBarrier barrier{};
        barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
        barrier.oldLayout = oldLayout;
        barrier.newLayout = newLayout;
        barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.image = image;
        barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        barrier.subresourceRange.baseMipLevel = 0;
        barrier.subresourceRange.levelCount = 1;
        barrier.subresourceRange.baseArrayLayer = 0;
        barrier.subresourceRange.layerCount = 1;
        _w();

        VkPipelineStageFlags sourceStage;
        VkPipelineStageFlags destinationStage;
        _w();

        if (oldLayout == VK_IMAGE_LAYOUT_UNDEFINED && newLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL) {
            barrier.srcAccessMask = 0;
            barrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
            sourceStage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
            destinationStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
        } else if (oldLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL &&
                   newLayout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL) {
            barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
            barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
            sourceStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
            destinationStage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
        } else if (oldLayout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL &&
                   newLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL) { // ✅ ДОБАВЛЕН НОВЫЙ БЛОК
            barrier.srcAccessMask = VK_ACCESS_SHADER_READ_BIT;
            barrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
            sourceStage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
            destinationStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
        } else {
            throw std::invalid_argument("unsupported layout transition!");
        }
        _w();

        vkCmdPipelineBarrier(
                commandBuffer,
                sourceStage, destinationStage,
                0,
                0, nullptr,
                0, nullptr,
                1, &barrier
        );
    }

    // Копирование данных из буфера в изображение
    void VulkanTextureManager::CopyBufferToImage(VkBuffer buffer, VkImage image, uint32_t width, uint32_t height) {
        VkCommandBuffer commandBuffer = BeginSingleTimeCommands();

        VkBufferImageCopy region{};
        region.bufferOffset = 0;
        region.bufferRowLength = 0;
        region.bufferImageHeight = 0;
        region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        region.imageSubresource.mipLevel = 0;
        region.imageSubresource.baseArrayLayer = 0;
        region.imageSubresource.layerCount = 1;
        region.imageOffset = {0, 0, 0};
        region.imageExtent = {width, height, 1};

        vkCmdCopyBufferToImage(
                commandBuffer,
                buffer,
                image,
                VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                1,
                &region
        );

        EndSingleTimeCommands(commandBuffer);
    }

    // Вспомогательный метод для поиска типа памяти
    uint32_t VulkanTextureManager::FindMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties) {
        VkPhysicalDeviceMemoryProperties memProperties;
        vkGetPhysicalDeviceMemoryProperties(m_physicalDevice->handle, &memProperties);

        for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++) {
            if ((typeFilter & (1 << i)) && (memProperties.memoryTypes[i].propertyFlags & properties) == properties) {
                return i;
            }
        }

        throw std::runtime_error("failed to find suitable memory type!");
    }

    /**
     * @brief Создает VkImage и выделяет для него память.
     * @param width Ширина изображения.
     * @param height Высота изображения.
     * @param format Формат изображения.
     * @param tiling Тип тайлинга.
     * @param usage Флаги использования изображения.
     * @param properties Флаги свойств памяти.
     * @param image Ссылка на VkImage, куда будет записан результат.
     * @param imageMemory Ссылка на VkDeviceMemory, куда будет записана выделенная память.
     */
    void VulkanTextureManager::CreateImage(uint32_t width, uint32_t height, VkFormat format, VkImageTiling tiling,
                                           VkImageUsageFlags usage, VkMemoryPropertyFlags properties, VkImage &image,
                                           VkDeviceMemory &imageMemory) {
        // 1. Заполняем структуру VkImageCreateInfo
        VkImageCreateInfo imageInfo{};
        imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
        imageInfo.imageType = VK_IMAGE_TYPE_2D;
        imageInfo.extent.width = width;
        imageInfo.extent.height = height;
        imageInfo.extent.depth = 1; // 2D изображение имеет глубину 1
        imageInfo.mipLevels = 1;
        imageInfo.arrayLayers = 1;
        imageInfo.format = format;
        imageInfo.tiling = tiling;
        imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        imageInfo.usage = usage;
        imageInfo.samples = VK_SAMPLE_COUNT_1_BIT; // Мы не используем мультисэмплинг для текстур
        imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE; // Только одна очередь будет иметь доступ

        // 2. Создаем VkImage
        if (vkCreateImage(m_device->handle, &imageInfo, nullptr, &image) != VK_SUCCESS) {
            throw std::runtime_error("failed to create image!");
        }

        // 3. Выделяем память для изображения
        VkMemoryRequirements memRequirements;
        vkGetImageMemoryRequirements(m_device->handle, image, &memRequirements);

        VkMemoryAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocInfo.allocationSize = memRequirements.size;
        allocInfo.memoryTypeIndex = FindMemoryType(memRequirements.memoryTypeBits, properties);

        if (vkAllocateMemory(m_device->handle, &allocInfo, nullptr, &imageMemory) != VK_SUCCESS) {
            throw std::runtime_error("failed to allocate image memory!");
        }

        // 4. Привязываем память к изображению
        vkBindImageMemory(m_device->handle, image, imageMemory, 0);
    }

    VkImageView VulkanTextureManager::CreateImageView(VkDevice device, VkImage image, VkFormat format,
                                                      VkImageAspectFlags aspectFlags) {
        // 1. Заполняем структуру VkImageViewCreateInfo
        VkImageViewCreateInfo viewInfo{};
        viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        viewInfo.image = image;
        viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        viewInfo.format = format;

        // 2. Настройка swizzle-компонентов
        // Эта настройка позволяет переупорядочить или отбросить компоненты цвета.
        // Например, можно использовать красный компонент для всех каналов (r,g,b,a) для создания градации серого.
        // В нашем случае, мы используем стандартное отображение (identity swizzle).
        viewInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
        viewInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
        viewInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
        viewInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;

        // 3. Настройка диапазона суб-ресурсов
        // Это определяет, какие мип-уровни и слои массива будут доступны через это представление.
        viewInfo.subresourceRange.aspectMask = aspectFlags;
        viewInfo.subresourceRange.baseMipLevel = 0;
        viewInfo.subresourceRange.levelCount = 1; // Мы не используем мипмапы
        viewInfo.subresourceRange.baseArrayLayer = 0;
        viewInfo.subresourceRange.layerCount = 1;

        // 4. Создаем VkImageView
        VkImageView imageView;
        if (vkCreateImageView(device, &viewInfo, nullptr, &imageView) != VK_SUCCESS) {
            throw std::runtime_error("Failed to create image view!");
        }

        return imageView;
    }

    VkSampler VulkanTextureManager::CreateSampler(VkDevice device) {
        // 1. Заполняем структуру VkSamplerCreateInfo
        VkSamplerCreateInfo samplerInfo{};
        samplerInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;

        // 2. Настройка фильтров:
        // VK_FILTER_LINEAR обеспечивает плавное сглаживание, в то время как VK_FILTER_NEAREST дает пиксельный эффект.
        // Мы используем линейную фильтрацию для масштабирования.
        samplerInfo.magFilter = VK_FILTER_LINEAR;
        samplerInfo.minFilter = VK_FILTER_LINEAR;

        // 3. Режимы адресации (режим "обёртки" текстуры):
        // Определяет, как текстурные координаты вне диапазона [0, 1] будут обрабатываться.
        // VK_SAMPLER_ADDRESS_MODE_REPEAT повторяет текстуру.
        // VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE растягивает крайние пиксели.
        samplerInfo.addressModeU = VK_SAMPLER_ADDRESS_MODE_REPEAT;
        samplerInfo.addressModeV = VK_SAMPLER_ADDRESS_MODE_REPEAT;
        samplerInfo.addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT;

        // 4. Анизотропная фильтрация
        // Это один из самых важных параметров для качества текстур, особенно на наклонных поверхностях.
        // Мы включаем её и устанавливаем максимальный уровень.
        samplerInfo.anisotropyEnable = VK_TRUE;
        samplerInfo.maxAnisotropy = 16.0f; // Максимальное значение зависит от устройства

        // 5. Остальные настройки
        samplerInfo.borderColor = VK_BORDER_COLOR_INT_OPAQUE_BLACK;
        samplerInfo.unnormalizedCoordinates = VK_FALSE; // Мы работаем с координатами от 0 до 1
        samplerInfo.compareEnable = VK_FALSE;
        samplerInfo.compareOp = VK_COMPARE_OP_ALWAYS;
        samplerInfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
        samplerInfo.mipLodBias = 0.0f;
        samplerInfo.minLod = 0.0f;
        samplerInfo.maxLod = 1.0f; // Для одной текстуры без мипмапов

        // 6. Создаем VkSampler
        VkSampler sampler;
        if (vkCreateSampler(device, &samplerInfo, nullptr, &sampler) != VK_SUCCESS) {
            throw std::runtime_error("Failed to create texture sampler!");
        }

        return sampler;
    }

}