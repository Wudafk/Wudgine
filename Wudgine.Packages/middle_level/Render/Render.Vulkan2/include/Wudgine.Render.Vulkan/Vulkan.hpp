#pragma once

#include "Wudgine.Render.Vulkan/VulkanTypes.hpp"
#include <vector>
#include <stdexcept>
#include "DI/DIContainer.hpp"
#include "VulkanWindowParams.hpp"

namespace Wudgine::Render::Vulkan {

    const int MAX_FRAMES_IN_FLIGHT = 2;

// Вспомогательная структура для индексов очередей
    struct QueueFamilyIndices {
        uint32_t graphicsFamily;
        uint32_t presentFamily;
        bool graphicsFamilyHasValue = false;
        bool presentFamilyHasValue = false;

        bool isComplete() { return graphicsFamilyHasValue && presentFamilyHasValue; }
    };

// Новая структура для поддержки свопчейна
    struct SwapChainSupportDetails {
        VkSurfaceCapabilitiesKHR capabilities;
        std::vector<VkSurfaceFormatKHR> formats;
        std::vector<VkPresentModeKHR> presentModes;
    };

    class Vulkan {
    public:
        CONSTRUCTOR_ARGS_NEW(Wudgine::Render::Vulkan::Vulkan,
                         Wu::DI::DIContainer,
                         Wudgine::Render::Vulkan::VulkanWindowParams
        );
        Vulkan(std::shared_ptr<Wu::DI::DIContainer> diContainer, std::shared_ptr<VulkanWindowParams> windowParams);

        ~Vulkan();

        // Запрещаем копирование
        Vulkan(const Vulkan &) = delete;

        Vulkan &operator=(const Vulkan &) = delete;

        void Shutdown();

        // Геттеры для Vulkan-хэндлов
//        [[nodiscard]] VkInstance getInstance() const { return m_instance; }

//        [[nodiscard]] VkPhysicalDevice getPhysicalDevice() const { return m_physicalDevice; }

//        [[nodiscard]] VkDevice getDevice() const { return m_device; }

//        [[nodiscard]] VkQueue getGraphicsQueue() const { return m_graphicsQueue; }
//
//        [[nodiscard]] VkQueue getPresentQueue() const { return m_presentQueue; }
//
//        [[nodiscard]] VkSurfaceKHR getSurface() const { return m_surface; }
//
//        [[nodiscard]] VkCommandPool getCommandPool() const { return m_commandPool; }

        [[nodiscard]] VkSwapchainKHR getSwapChain() const { return m_swapChain; }

        [[nodiscard]] const std::vector<VkImage> &getSwapChainImages() const { return m_swapChainImages; }

        [[nodiscard]] const std::vector<VkImageView> &getSwapChainImageViews() const { return m_swapChainImageViews; }

        [[nodiscard]] VkFormat getSwapChainImageFormat() const { return m_swapChainImageFormat; }

        [[nodiscard]] std::shared_ptr<Wu::DI::OpaqueHandle<VkExtent2D>> getSwapChainExtent() const { return m_diContainer->get<Wu::DI::OpaqueHandle<VkExtent2D>>(); }

        [[nodiscard]] const VkPhysicalDeviceLimits& getPhysicalDeviceLimits() const { return m_physicalDeviceProperties.limits; }

        [[nodiscard]] VkFormat findDepthFormat() const;

        // Новые публичные методы для создания ресурсов, которые будут вызываться из `VulkanRenderer`.
        void createImage(uint32_t width, uint32_t height, VkFormat format, VkImageTiling tiling, VkImageUsageFlags usage, VkMemoryPropertyFlags properties, VkImage& image, VkDeviceMemory& imageMemory);
        VkImageView createImageView(VkImage image, VkFormat format, VkImageAspectFlags aspectFlags);
        void transitionImageLayout(VkImage image, VkFormat format, VkImageLayout oldLayout, VkImageLayout newLayout);

        void createSwapChain();
        void createImageViews(); // This is also a new required method

        VkCommandBuffer BeginSingleTimeCommands();
        void EndSingleTimeCommands(VkCommandBuffer commandBuffer);

        VkShaderModule createShaderModule(const std::vector<char>& code);

//        VkQueue GetGraphicsQueue() {return m_graphicsQueue;}
//        VkCommandPool GetCommandPool() {return m_commandPool;}



    private:
        void cleanup();

        bool checkValidationLayerSupport();

        void createInstance();

        void setupDebugMessenger();

        void createSurface(void *nativeHandle);

        void pickPhysicalDevice();

        bool checkDeviceExtensionSupport(VkPhysicalDevice device);

        bool isDeviceSuitable(VkPhysicalDevice device);

        void createLogicalDevice();

        void createCommandPool();

        void cleanupSwapChain();

        // Вспомогательные методы для свопчейна
        SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice device);

        QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device);

        VkSurfaceFormatKHR chooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR> &availableFormats);

        VkPresentModeKHR chooseSwapPresentMode(const std::vector<VkPresentModeKHR> &availablePresentModes);

        VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR &capabilities);

        VkFormat findSupportedFormat(const std::vector<VkFormat>& candidates, VkImageTiling tiling, VkFormatFeatureFlags features) const;

        void CreateBuffer(VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties, VkBuffer& buffer, VkDeviceMemory& bufferMemory);
        uint32_t findMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties) const;

        std::shared_ptr<Wu::DI::DIContainer> m_diContainer;
//        VkInstance m_instance = VK_NULL_HANDLE;
        VkDebugUtilsMessengerEXT m_debugMessenger = VK_NULL_HANDLE;
//        VkPhysicalDevice m_physicalDevice = VK_NULL_HANDLE;
//        VkDevice m_device = VK_NULL_HANDLE;
//        VkQueue m_graphicsQueue = VK_NULL_HANDLE;
//        VkQueue m_presentQueue = VK_NULL_HANDLE;
//        VkSurfaceKHR m_surface = VK_NULL_HANDLE;
//        VkCommandPool m_commandPool = VK_NULL_HANDLE;

        // Ресурсы свопчейна
        VkSwapchainKHR m_swapChain = VK_NULL_HANDLE;
        std::vector<VkImage> m_swapChainImages;
        std::vector<VkImageView> m_swapChainImageViews;
        VkFormat m_swapChainImageFormat;
//        VkExtent2D m_swapChainExtent;

        VkPhysicalDeviceProperties m_physicalDeviceProperties;

        std::shared_ptr<VulkanWindowParams> m_windowParams;

#ifdef NDEBUG
        const bool enableValidationLayers = false;
#else
        const bool enableValidationLayers = true;
#endif
        const std::vector<const char*> validationLayers = {
                "VK_LAYER_KHRONOS_validation"
        };
        const std::vector<const char*> deviceExtensions = {
                VK_KHR_SWAPCHAIN_EXTENSION_NAME,
                "VK_KHR_portability_subset",
//            "VK_KHR_get_physical_device_properties2"
        };
    };

}