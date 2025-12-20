#pragma once

#include <string>
#include <unordered_map>
#include <memory>

#include "Wudgine.Render/iTextureManager.hpp"
#include "Wudgine.Render.Vulkan/VulkanTypes.hpp"
#include "Wudgine.Asset/AssetGUID.hpp"
#include "Wudgine.Asset.Texture/Types/TextureAsset.hpp"
#include "DI/DIContainer.hpp"

namespace Wudgine::Asset {
    class AssetRegistry;
}

namespace Wudgine::Render::Vulkan {
    using namespace Wudgine::Asset;
    using namespace Wudgine::Asset::Texture;

    // Вспомогательная структура для хранения ресурсов текстуры
    struct TextureData {
        VkImage image;
        VkDeviceMemory imageMemory;
        VkImageView imageView;
        VkSampler sampler;
        uint32_t width;
        uint32_t height;
        VkFormat format;
    };

    class VulkanTextureManager : public Wudgine::Render::iTextureManager {
    public:

        VulkanTextureManager(
            std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice> > device,
            std::shared_ptr<Wu::DI::OpaqueHandle<VkPhysicalDevice> > physicalDevice,
            std::shared_ptr<Wudgine::Render::Vulkan::GraphicsQueueOpaqueHandle<VkQueue> > graphicsQueue,
            std::shared_ptr<Wu::DI::OpaqueHandle<VkCommandPool> > commandPool,
            std::shared_ptr<Wudgine::Asset::AssetRegistry> assetRegistry,
            std::shared_ptr<class VulkanBufferManager> bufferManager
        );
        CONSTRUCTOR_ARGS_NEW(Wudgine::Render::Vulkan::VulkanTextureManager,
                             Wu::DI::OpaqueHandle<VkDevice>,
                             Wu::DI::OpaqueHandle<VkPhysicalDevice>,
                             Wudgine::Render::Vulkan::GraphicsQueueOpaqueHandle<VkQueue>,
                             Wu::DI::OpaqueHandle<VkCommandPool>,
                             Wudgine::Asset::AssetRegistry,
                             Wudgine::Render::Vulkan::VulkanBufferManager
        );

        ~VulkanTextureManager();

        // Основной метод для загрузки и подготовки текстуры
        void PrepareTexture(std::shared_ptr<const Asset::Texture::TextureAsset> textureAsset);

        // Методы для получения Vulkan-ресурсов по идентификатору
        VkImageView GetImageView(const TextureId &id) const;

        VkSampler GetSampler(const TextureId &id) const;

        void UpdateTextureBuffer(Wudgine::Asset::Texture::TextureId textureId,
                                 const void *buffer,
                                 int width,
                                 int height) override;

        Wudgine::Asset::Texture::TextureId CreateRuntimeTexture(int width, int height, const std::string & prefix = "runtime") override;

        // Вспомогательные методы для создания ресурсов
        void CreateImage(uint32_t width, uint32_t height, VkFormat format, VkImageTiling tiling,
                         VkImageUsageFlags usage, VkMemoryPropertyFlags properties, VkImage &image,
                         VkDeviceMemory &imageMemory);

        void TransitionImageLayout(VkCommandBuffer commandBuffer, VkImage image, VkFormat format,
                                   VkImageLayout oldLayout, VkImageLayout newLayout);

        void CopyBufferToImage(VkBuffer buffer, VkImage image, uint32_t width, uint32_t height);

        VkCommandBuffer BeginSingleTimeCommands();

        void EndSingleTimeCommands(VkCommandBuffer commandBuffer);

        uint32_t FindMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties);

        VkImageView CreateImageView(VkDevice device, VkImage image, VkFormat format, VkImageAspectFlags aspectFlags);

        VkSampler CreateSampler(VkDevice device);

    private:
        std::unordered_map<Wudgine::Asset::Texture::TextureId, VkImageView> m_imageViews;
        std::unordered_map<Wudgine::Asset::Texture::TextureId, VkSampler> m_samplers;
        std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice> > m_device;
        std::shared_ptr<Wu::DI::OpaqueHandle<VkPhysicalDevice> > m_physicalDevice;
        std::shared_ptr<Wudgine::Render::Vulkan::GraphicsQueueOpaqueHandle<VkQueue> > m_graphicsQueue;
        std::shared_ptr<Wu::DI::OpaqueHandle<VkCommandPool> > m_commandPool;
        std::shared_ptr<class AssetRegistry> m_assetRegistry;
        std::shared_ptr<VulkanBufferManager> m_bufferManager;

        // Кэш для хранения загруженных текстур
        std::unordered_map<AssetGUID, TextureData> m_textureCache;

        void AllocateRuntimeResources(TextureId id, uint32_t width, uint32_t height, VkFormat format);
        VkFormat ConvertToVkFormat(Asset::Texture::TextureAsset::Format format);
        Asset::Texture::TextureAsset::Format ConvertToLocalFormat(VkFormat vkFormat);



    };


}

