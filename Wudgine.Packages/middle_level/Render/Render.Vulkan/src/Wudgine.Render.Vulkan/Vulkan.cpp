#include "Wudgine.Render.Vulkan/Vulkan.hpp"
#include "DI/DIContainer.hpp"
#include <iostream>
#include <set>
#include "Debug/Debug.hpp"
#include "vulkan/vulkan_core.h"

#ifdef __APPLE__

#include "vulkan/vulkan_macos.h"

#endif

namespace Wudgine::Render::Vulkan {


    // Объявление глобального указателя на функцию
    static PFN_vkDestroyDebugUtilsMessengerEXT g_vkDestroyDebugUtilsMessengerEXT;

    static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(
            VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
            VkDebugUtilsMessageTypeFlagsEXT messageType,
            const VkDebugUtilsMessengerCallbackDataEXT *pCallbackData,
            void *pUserData) {
        std::cerr << "validation layer: " << pCallbackData->pMessage << std::endl;
        return VK_FALSE;
    }

// Реализация конструктора
    Vulkan::Vulkan(std::shared_ptr<Wu::DI::DIContainer> diContainer, std::shared_ptr<VulkanWindowParams> windowParams)
            : m_diContainer(diContainer), m_windowParams(windowParams) {
        createInstance();
        setupDebugMessenger();
        createSurface();
        pickPhysicalDevice();
        createLogicalDevice();
        createCommandPool();
        createSwapChain();
        createImageViews();
    }

// Реализация деструктора
// Реализация деструктора
    Vulkan::~Vulkan() {
        Shutdown();
//
//        if (m_commandPool != VK_NULL_HANDLE) {
//            vkDestroyCommandPool(m_device, m_commandPool, nullptr);
//        }
//
//        // Уничтожаем все представления изображений свопчейна
//        for (auto imageView : m_swapChainImageViews) {
//            vkDestroyImageView(m_device, imageView, nullptr);
//        }
//        m_swapChainImageViews.clear();
//
//        if (m_swapChain != VK_NULL_HANDLE) {
//            vkDestroySwapchainKHR(m_device, m_swapChain, nullptr);
//        }
//
//        // Заметьте, vkDestroyDevice() теперь вызывается только после уничтожения всех
//        // дочерних объектов, включая те, что в VulkanRenderer
//        if (m_device != VK_NULL_HANDLE) {
//            vkDestroyDevice(m_device, nullptr);
//        }
//
//        // Уничтожаем отладочный мессенджер
//        // Это должен быть последний объект, уничтожаемый перед инстансом
//        if (enableValidationLayers) {
//            auto func = (PFN_vkDestroyDebugUtilsMessengerEXT) vkGetInstanceProcAddr(m_instance, "vkDestroyDebugUtilsMessengerEXT");
//            if (func != nullptr && m_debugMessenger != VK_NULL_HANDLE) {
//                func(m_instance, m_debugMessenger, nullptr);
//            }
//        }
//
//        if (m_surface != VK_NULL_HANDLE) {
//            vkDestroySurfaceKHR(m_instance, m_surface, nullptr);
//        }
//
//        if (m_instance != VK_NULL_HANDLE) {
//            vkDestroyInstance(m_instance, nullptr);
//        }
    }

    void Vulkan::Shutdown() {
        cleanup();
    }

    void Vulkan::cleanupSwapChain() {
        auto device = m_diContainer->get<Wu::DI::OpaqueHandle<VkDevice>>();

        for (auto imageView: m_swapChainImageViews) {
            vkDestroyImageView(device->handle, imageView, nullptr);
        }
        vkDestroySwapchainKHR(device->handle, m_swapChain, nullptr);
    }

    void Vulkan::cleanup() {
        auto device = m_diContainer->get<Wu::DI::OpaqueHandle<VkDevice>>();

        vkDeviceWaitIdle(device->handle);

        cleanupSwapChain();

        auto commandPool = m_diContainer->get<Wu::DI::OpaqueHandle<VkCommandPool>>();
        auto instance = m_diContainer->get<Wu::DI::OpaqueHandle<VkInstance>>();
        auto surface = m_diContainer->get<Wu::DI::OpaqueHandle<VkSurfaceKHR>>();

        if (commandPool->handle != VK_NULL_HANDLE) {
            vkDestroyCommandPool(device->handle, commandPool->handle, nullptr);
            commandPool->handle = VK_NULL_HANDLE;
        }

        if (device->handle != VK_NULL_HANDLE) {
            vkDestroyDevice(device->handle, nullptr);
            device->handle = VK_NULL_HANDLE;
        }

        if (m_debugMessenger != VK_NULL_HANDLE && g_vkDestroyDebugUtilsMessengerEXT) {
            g_vkDestroyDebugUtilsMessengerEXT(instance->handle, m_debugMessenger, nullptr);
            m_debugMessenger = VK_NULL_HANDLE;
        }

        if (surface->handle != VK_NULL_HANDLE) {
            vkDestroySurfaceKHR(instance->handle, surface->handle, nullptr);
            surface->handle = VK_NULL_HANDLE;
        }

        if (instance->handle != VK_NULL_HANDLE) {
            vkDestroyInstance(instance->handle, nullptr);
            instance->handle = VK_NULL_HANDLE;
        }

    }

    bool Vulkan::checkValidationLayerSupport() {
        uint32_t layerCount;
        vkEnumerateInstanceLayerProperties(&layerCount, nullptr);

        std::vector<VkLayerProperties> availableLayers(layerCount);
        vkEnumerateInstanceLayerProperties(&layerCount, availableLayers.data());

        for (const char *layerName: validationLayers) {
            bool layerFound = false;
            for (const auto &layerProperties: availableLayers) {
                if (strcmp(layerName, layerProperties.layerName) == 0) {
                    layerFound = true;
                    break;
                }
            }
            if (!layerFound) {
                return false;
            }
        }
        return true;
    }

// Реализация методов
    void Vulkan::createInstance() {
        // Проверка поддержки слоев валидации, если они включены
        if (enableValidationLayers && !checkValidationLayerSupport()) {
            DEBUG::Assert(false, "Validation layers requested, but not available!");
        }

        VkApplicationInfo appInfo{};
        appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        appInfo.pApplicationName = "Wudgine";
        appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
        appInfo.pEngineName = "Wudgine Engine";
        appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
        appInfo.apiVersion = VK_API_VERSION_1_0;

        VkInstanceCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        createInfo.pApplicationInfo = &appInfo;

//         // Включение расширения для перечисления портативных драйверов
//         createInfo.flags |= VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;
//
//         // Получение списка необходимых расширений
//         std::vector<const char *> requiredExtensions;
//         // Добавляем расширения, специфичные для платформы
// #ifdef __APPLE__
//         requiredExtensions.push_back(VK_KHR_SURFACE_EXTENSION_NAME);
//         requiredExtensions.push_back(VK_MVK_MACOS_SURFACE_EXTENSION_NAME);
//         // Добавляем обязательное для MoltenVK расширение
//         requiredExtensions.push_back("VK_KHR_portability_enumeration");
// #elif defined(_WIN32)
//         requiredExtensions.push_back(VK_KHR_SURFACE_EXTENSION_NAME);
//     requiredExtensions.push_back(VK_KHR_WIN32_SURFACE_EXTENSION_NAME);
// #elif defined(__ANDROID__)
//     requiredExtensions.push_back(VK_KHR_SURFACE_EXTENSION_NAME);
//     requiredExtensions.push_back(VK_KHR_ANDROID_SURFACE_EXTENSION_NAME);
// #else
//     // Добавьте расширения для других платформ, например XCB/Xlib
// #endif
//
//         // ✅ ИСПРАВЛЕНИЕ: Перемещаем расширение `VK_KHR_get_physical_device_properties2`
//         // из списка расширений устройства в список расширений инстанса.
//         requiredExtensions.push_back(VK_KHR_GET_PHYSICAL_DEVICE_PROPERTIES_2_EXTENSION_NAME);
        //
        //
        // // Добавляем расширение для отладки, если включены слои валидации
        // if (enableValidationLayers) {
        //     requiredExtensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
        // }

        // --- НАЧАЛО ИЗМЕНЕНИЙ ---

        // 1. Получаем расширения от GLFW через наш интерфейс iVulkanWindow
        auto requiredExtensions = m_windowParams->window->GetRequiredVulkanExtensions();

        // 2. Добавляем расширения, которые не зависят от оконной системы
#ifdef __APPLE__
        // Для MoltenVK (на macOS) требуется это расширение. GLFW его не добавляет.
        requiredExtensions.push_back(VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME);
        // И флаг для инстанса
        createInfo.flags |= VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;
#endif

        // Добавляем расширение для отладки, если включены слои валидации
        if (enableValidationLayers) {
            requiredExtensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
        }

        // ✅ ИСПРАВЛЕНИЕ: Это расширение тоже нужно для MoltenVK, но GLFW обычно его включает.
        // Оставим его для надежности, если понадобится.
        // requiredExtensions.push_back(VK_KHR_GET_PHYSICAL_DEVICE_PROPERTIES_2_EXTENSION_NAME);

        // --- КОНЕЦ ИЗМЕНЕНИЙ ---

        // Проверка, что все запрашиваемые расширения доступны
        uint32_t extensionCount;
        vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, nullptr);
        std::vector<VkExtensionProperties> availableExtensions(extensionCount);
        vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, availableExtensions.data());

        std::set<std::string> missingExtensions;
        for (const char *extName: requiredExtensions) {
            missingExtensions.insert(extName);
        }

        for (const auto &extProps: availableExtensions) {
            missingExtensions.erase(extProps.extensionName);
        }

        if (!missingExtensions.empty()) {
            for (const auto &missingExt: missingExtensions) {
                std::cerr << "Required extension not found: " << missingExt << std::endl;
            }
            DEBUG::Assert(false, "Failed to find all required Vulkan extensions!");
        }

        createInfo.enabledExtensionCount = static_cast<uint32_t>(requiredExtensions.size());
        createInfo.ppEnabledExtensionNames = requiredExtensions.data();

        // Настройка слоев валидации
        VkDebugUtilsMessengerCreateInfoEXT debugCreateInfo{};
        if (enableValidationLayers) {
            createInfo.enabledLayerCount = static_cast<uint32_t>(validationLayers.size());
            createInfo.ppEnabledLayerNames = validationLayers.data();
            debugCreateInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
            debugCreateInfo.messageSeverity =
                    VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
                    VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
            debugCreateInfo.messageType =
                    VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
                    VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
            debugCreateInfo.pfnUserCallback = debugCallback;
            createInfo.pNext = (VkDebugUtilsMessengerCreateInfoEXT *) &debugCreateInfo;
        } else {
            createInfo.enabledLayerCount = 0;
            createInfo.pNext = nullptr;
        }

        auto instance = m_diContainer->Register(std::make_shared<Wu::DI::OpaqueHandle<VkInstance>>());

        // Создание экземпляра Vulkan
        if (vkCreateInstance(&createInfo, nullptr, &instance->handle) != VK_SUCCESS) {
            DEBUG::Assert(false, "Failed to create Vulkan instance!");
        }
    }

// Вспомогательная функция для создания отладочного мессенджера
    VkResult CreateDebugUtilsMessengerEXT(
            VkInstance instance,
            const VkDebugUtilsMessengerCreateInfoEXT *pCreateInfo,
            const VkAllocationCallbacks *pAllocator,
            VkDebugUtilsMessengerEXT *pDebugMessenger) {
        auto func = (PFN_vkCreateDebugUtilsMessengerEXT) vkGetInstanceProcAddr(instance,
                                                                               "vkCreateDebugUtilsMessengerEXT");
        if (func != nullptr) {
            return func(instance, pCreateInfo, pAllocator, pDebugMessenger);
        } else {
            return VK_ERROR_EXTENSION_NOT_PRESENT;
        }
    }

//    void Vulkan::setupDebugMessenger() {
//        if (!enableValidationLayers) return;
//        VkDebugUtilsMessengerCreateInfoEXT createInfo{};
//        createInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
//        createInfo.messageSeverity =
//                VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
//                VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
//        createInfo.messageType =
//                VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
//                VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
//        createInfo.pfnUserCallback = debugCallback;
//        if (CreateDebugUtilsMessengerEXT(m_instance, &createInfo, nullptr, &m_debugMessenger) != VK_SUCCESS) {
//            DEBUG::Assert(false, "failed to set up debug messenger!");
//        }
//
//        auto func = (PFN_vkCreateDebugUtilsMessengerEXT) vkGetInstanceProcAddr(m_instance,
//                                                                               "vkCreateDebugUtilsMessengerEXT");
//        if (func != nullptr) {
//            func(m_instance, &createInfo, nullptr, &m_debugMessenger);
//            // Сохраняем указатель на функцию уничтожения
//            g_vkDestroyDebugUtilsMessengerEXT = (PFN_vkDestroyDebugUtilsMessengerEXT) vkGetInstanceProcAddr(m_instance,
//                                                                                                            "vkDestroyDebugUtilsMessengerEXT");
//        }
//    }

    void Vulkan::setupDebugMessenger() {
        if (!enableValidationLayers) return;

        VkDebugUtilsMessengerCreateInfoEXT createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
        createInfo.messageSeverity =
                VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT |
                VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
                VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
        createInfo.messageType =
                VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
                VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
                VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
        createInfo.pfnUserCallback = debugCallback;

        auto instance = m_diContainer->get<Wu::DI::OpaqueHandle<VkInstance>>();

        // Получаем функцию создания
        auto funcCreate = (PFN_vkCreateDebugUtilsMessengerEXT)
                vkGetInstanceProcAddr(instance->handle, "vkCreateDebugUtilsMessengerEXT");

        if (funcCreate != nullptr) {
            VkResult result = funcCreate(instance->handle, &createInfo, nullptr, &m_debugMessenger);
            if (result != VK_SUCCESS) {
                DEBUG::Assert(false, "Failed to create debug messenger!");
            }
        }

        // Получаем функцию уничтожения
        g_vkDestroyDebugUtilsMessengerEXT = (PFN_vkDestroyDebugUtilsMessengerEXT)
                vkGetInstanceProcAddr(instance->handle, "vkDestroyDebugUtilsMessengerEXT");
    }

    void Vulkan::createSurface() {
        auto instance = m_diContainer->get<Wu::DI::OpaqueHandle<VkInstance>>();
        auto surface = m_diContainer->Register(std::make_shared<Wu::DI::OpaqueHandle<VkSurfaceKHR>>());

        // Используем метод из нашего интерфейса iVulkanWindow,
        // который внутри вызовет glfwCreateWindowSurface.
        // Это работает на всех платформах, поддерживаемых GLFW.
        VkResult result = m_windowParams->window->CreateVulkanSurface(instance->handle, nullptr, &surface->handle);

        if (result != VK_SUCCESS) {
            DEBUG::Assert(false, "❌ Failed to create Vulkan surface using window wrapper! Error: " + std::to_string(result));
        }
    }

//     void Vulkan::createSurface2(void *nativeHandle) {
// //    void* nativeHandle = windowSystem->GetNativeWindowHandle();
//         if (!nativeHandle) {
//             DEBUG::Assert(false, "❌ Native window handle is NULL!");
//             return;
//         }
//         VkResult result;
// #ifdef WIN32
//         // Windows
//     VkWin32SurfaceCreateInfoKHR createInfo = {};
//     createInfo.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
//     createInfo.hwnd = static_cast<HWND>(nativeHandle);
//     createInfo.hinstance = GetModuleHandle(nullptr); // Если у вас есть hinstance, используйте его
//     result = vkCreateWin32SurfaceKHR(m_instance, &createInfo, nullptr, &m_surface);
//
//     //#elif defined(__APPLE__) && defined(VK_USE_PLATFORM_MACOS_MVK)
// #elif __APPLE__
//         // macOS
//         VkMacOSSurfaceCreateInfoMVK createInfo = {};
//         createInfo.sType = VK_STRUCTURE_TYPE_MACOS_SURFACE_CREATE_INFO_MVK;
//         createInfo.pView = nativeHandle;
//         auto instance = m_diContainer->get<Wu::DI::OpaqueHandle<VkInstance>>();
//         auto surface = m_diContainer->Register(std::make_shared<Wu::DI::OpaqueHandle<VkSurfaceKHR>>());
//
//         result = vkCreateMacOSSurfaceMVK(instance->handle, &createInfo, nullptr, &surface->handle);
// #elif __ANDROID__
//         // Android
//     VkAndroidSurfaceCreateInfoKHR createInfo{};
//     createInfo.sType = VK_STRUCTURE_TYPE_ANDROID_SURFACE_CREATE_INFO_KHR;
//     createInfo.window = static_cast<ANativeWindow*>(nativeHandle);
//     result = vkCreateAndroidSurfaceKHR(m_instance, &createInfo, nullptr, &m_surface);
//
// #elif defined(VK_USE_PLATFORM_XLIB_KHR)
//     // Linux (Xlib)
//     VkXlibSurfaceCreateInfoKHR createInfo{};
//     createInfo.sType = VK_STRUCTURE_TYPE_XLIB_SURFACE_CREATE_INFO_KHR;
//     createInfo.dpy = static_cast<Display*>(nativeHandle);
//     createInfo.window = static_cast<Window>(windowSystem->GetNativeWindowXID()); // Требуется дополнительный метод в IWindowSystem
//     result = vkCreateXlibSurfaceKHR(m_instance, &createInfo, nullptr, &m_surface);
//
// #else
//     DEBUG::Assert(false, "❌ Unsupported platform for surface creation!");
//     result = VK_ERROR_UNKNOWN;
// #endif
//
//         if (result != VK_SUCCESS) {
//             DEBUG::Assert(false, "❌ Failed to create Vulkan surface! Error: " + std::to_string(result));
//         }
//     }


    bool Vulkan::checkDeviceExtensionSupport(VkPhysicalDevice device) {
        uint32_t extensionCount;
        vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, nullptr);

        std::vector<VkExtensionProperties> availableExtensions(extensionCount);
        vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, availableExtensions.data());

        std::set<std::string> requiredExtensions(deviceExtensions.begin(), deviceExtensions.end());

        std::cout << "Available device extensions:" << std::endl;
        for (const auto &extension: availableExtensions) {
            std::cout << "  - " << extension.extensionName << std::endl;
            requiredExtensions.erase(extension.extensionName);
        }

        std::cout << "Missing required extensions:" << std::endl;
        for (const auto &missingExtension: requiredExtensions) {
            std::cerr << "  ❌ " << missingExtension << std::endl;
        }

        return requiredExtensions.empty();
    }

    bool Vulkan::isDeviceSuitable(VkPhysicalDevice device) {
        VkPhysicalDeviceProperties deviceProperties;
        VkPhysicalDeviceFeatures deviceFeatures;
        vkGetPhysicalDeviceProperties(device, &deviceProperties);
        vkGetPhysicalDeviceFeatures(device, &deviceFeatures);

        bool isDiscrete = deviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU;
        std::cout << "Checking GPU: " << deviceProperties.deviceName << " (Is Discrete: " << isDiscrete << ")"
                  << std::endl;

        bool extensionsSupported = checkDeviceExtensionSupport(device);
        if (!extensionsSupported) {
            std::cerr << "  ❌ Device does not support required extensions." << std::endl;
            return false;
        }
        std::cout << "  ✅ Device supports required extensions." << std::endl;

        QueueFamilyIndices indices = findQueueFamilies(device);
        bool queuesSupported = indices.isComplete();
        if (!queuesSupported) {
            std::cerr << "  ❌ Device does not support required queue families." << std::endl;
            return false;
        }
        std::cout << "  ✅ Device supports required queue families." << std::endl;

        bool swapChainAdequate = false;
        if (extensionsSupported) {
            SwapChainSupportDetails swapChainSupport = querySwapChainSupport(device);
            swapChainAdequate = !swapChainSupport.formats.empty() && !swapChainSupport.presentModes.empty();
        }
        if (!swapChainAdequate) {
            std::cerr << "  ❌ Device has inadequate swap chain support." << std::endl;
            return false;
        }
        std::cout << "  ✅ Device has adequate swap chain support." << std::endl;

        if (!deviceFeatures.samplerAnisotropy) {
            std::cerr << "  ❌ Device does not support sampler anisotropy." << std::endl;
            return false;
        }
        std::cout << "  ✅ Device supports sampler anisotropy." << std::endl;

        // ✅ ИСПРАВЛЕНО: Убираем проверку на дискретный GPU.
        // M2 Max является интегрированным, но полностью подходит.
        return extensionsSupported && queuesSupported && swapChainAdequate && deviceFeatures.samplerAnisotropy;
    }

    void Vulkan::pickPhysicalDevice() {
        auto instance = m_diContainer->get<Wu::DI::OpaqueHandle<VkInstance>>();

        uint32_t deviceCount = 0;
        vkEnumeratePhysicalDevices(instance->handle, &deviceCount, nullptr);
        if (deviceCount == 0) {
            DEBUG::Assert(false, "failed to find GPUs with Vulkan support!");
        }
        std::vector<VkPhysicalDevice> devices(deviceCount);
        vkEnumeratePhysicalDevices(instance->handle, &deviceCount, devices.data());

        for (const auto &device: devices) {
            if (isDeviceSuitable(device)) {
                auto physicalDevice = m_diContainer->Register(std::make_shared<Wu::DI::OpaqueHandle<VkPhysicalDevice>>(device));

//                m_physicalDevice = device;
                vkGetPhysicalDeviceProperties(physicalDevice->handle, &m_physicalDeviceProperties);
                break;
            }
        }

        auto physicalDevice = m_diContainer->get<Wu::DI::OpaqueHandle<VkPhysicalDevice>>();

        if (physicalDevice->handle == VK_NULL_HANDLE) {
            DEBUG::Assert(false, "failed to find a suitable GPU!");
        }
    }

    void Vulkan::createLogicalDevice() {
        auto physicalDevice = m_diContainer->get<Wu::DI::OpaqueHandle<VkPhysicalDevice>>();

        QueueFamilyIndices indices = findQueueFamilies(physicalDevice->handle);

        std::vector<VkDeviceQueueCreateInfo> queueCreateInfos;
        std::set<uint32_t> uniqueQueueFamilies = {indices.graphicsFamily,
                                                  indices.presentFamily};

        float queuePriority = 1.0f;
        for (uint32_t queueFamily: uniqueQueueFamilies) {
            VkDeviceQueueCreateInfo queueCreateInfo{};
            queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
            queueCreateInfo.queueFamilyIndex = queueFamily;
            queueCreateInfo.queueCount = 1;
            queueCreateInfo.pQueuePriorities = &queuePriority;
            queueCreateInfos.push_back(queueCreateInfo);
        }

        VkPhysicalDeviceFeatures deviceFeatures{};
        deviceFeatures.samplerAnisotropy = VK_TRUE;
        // Enable features like geometry shaders, etc. if needed

        VkDeviceCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        createInfo.pQueueCreateInfos = queueCreateInfos.data();
        createInfo.queueCreateInfoCount = static_cast<uint32_t>(queueCreateInfos.size());
        createInfo.pEnabledFeatures = &deviceFeatures;
        createInfo.enabledExtensionCount = static_cast<uint32_t>(deviceExtensions.size());
        createInfo.ppEnabledExtensionNames = deviceExtensions.data();

        // ... (Validation layers setup)

        auto device = m_diContainer->Register(std::make_shared<Wu::DI::OpaqueHandle<VkDevice>>());

        if (vkCreateDevice(physicalDevice->handle, &createInfo, nullptr, &device->handle) != VK_SUCCESS) {
            DEBUG::Assert(false, "failed to create logical device!");
        }

        auto graphicsQueue = m_diContainer->Register(std::make_shared<GraphicsQueueOpaqueHandle<VkQueue>>());
        auto presentQueue = m_diContainer->Register(std::make_shared<PresentQueueOpaqueHandle<VkQueue>>());

        vkGetDeviceQueue(device->handle, indices.graphicsFamily, 0, &graphicsQueue->handle);
        vkGetDeviceQueue(device->handle, indices.presentFamily, 0, &presentQueue->handle);
    }


    void Vulkan::createCommandPool() {
        auto device = m_diContainer->get<Wu::DI::OpaqueHandle<VkDevice>>();
        auto physicalDevice = m_diContainer->get<Wu::DI::OpaqueHandle<VkPhysicalDevice>>();

        QueueFamilyIndices queueFamilyIndices = findQueueFamilies(physicalDevice->handle);

        VkCommandPoolCreateInfo poolInfo{};
        poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        poolInfo.queueFamilyIndex = queueFamilyIndices.graphicsFamily;
        poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;

        auto commandPool = m_diContainer->Register(std::make_shared<Wu::DI::OpaqueHandle<VkCommandPool>>());

        if (vkCreateCommandPool(device->handle, &poolInfo, nullptr, &commandPool->handle) != VK_SUCCESS) {
            DEBUG::Assert(false, "failed to create command pool!");
        }
    }

    QueueFamilyIndices Vulkan::findQueueFamilies(VkPhysicalDevice device) {
        auto surface = m_diContainer->get<Wu::DI::OpaqueHandle<VkSurfaceKHR>>();

        // Код из VulkanRenderer::findQueueFamilies
        // ...
        QueueFamilyIndices indices;
        uint32_t queueFamilyCount = 0;
        vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, nullptr);
        std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
        vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, queueFamilies.data());

        int i = 0;
        for (const auto &queueFamily: queueFamilies) {
            if (queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT) {
                indices.graphicsFamily = i;
                indices.graphicsFamilyHasValue = true;
            }

            VkBool32 presentSupport = false;
            vkGetPhysicalDeviceSurfaceSupportKHR(device, i, surface->handle, &presentSupport);
            if (presentSupport) {
                indices.presentFamily = i;
                indices.presentFamilyHasValue = true;
            }

            if (indices.isComplete()) {
                break;
            }
            i++;
        }
        return indices;
    }

    SwapChainSupportDetails Vulkan::querySwapChainSupport(VkPhysicalDevice device) {
        auto surface = m_diContainer->get<Wu::DI::OpaqueHandle<VkSurfaceKHR>>();

        Wudgine::Render::Vulkan::SwapChainSupportDetails details;

        // Get surface capabilities
        vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, surface->handle, &details.capabilities);

        // Get surface formats
        uint32_t formatCount;
        vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface->handle, &formatCount, nullptr);
        if (formatCount != 0) {
            details.formats.resize(formatCount);
            vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface->handle, &formatCount, details.formats.data());
        }

        // Get presentation modes
        uint32_t presentModeCount;
        vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface->handle, &presentModeCount, nullptr);
        if (presentModeCount != 0) {
            details.presentModes.resize(presentModeCount);
            vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface->handle, &presentModeCount,
                                                      details.presentModes.data());
        }

        return details;
    }

    VkFormat Vulkan::findSupportedFormat(const std::vector<VkFormat> &candidates, VkImageTiling tiling,
                                         VkFormatFeatureFlags features) const {

        auto physicalDevice = m_diContainer->get<Wu::DI::OpaqueHandle<VkPhysicalDevice>>();

        for (VkFormat format: candidates) {
            VkFormatProperties props;
            vkGetPhysicalDeviceFormatProperties(physicalDevice->handle, format, &props);

            if (tiling == VK_IMAGE_TILING_LINEAR && (props.linearTilingFeatures & features) == features) {
                return format;
            } else if (tiling == VK_IMAGE_TILING_OPTIMAL && (props.optimalTilingFeatures & features) == features) {
                return format;
            }
        }
        throw std::runtime_error("failed to find supported format!");
    }

    VkFormat Vulkan::findDepthFormat() const {
        return findSupportedFormat(
                {VK_FORMAT_D32_SFLOAT, VK_FORMAT_D32_SFLOAT_S8_UINT, VK_FORMAT_D24_UNORM_S8_UINT},
                VK_IMAGE_TILING_OPTIMAL,
                VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT
        );
    }

// In Vulkan.cpp
    void Vulkan::createSwapChain() {
        auto device = m_diContainer->get<Wu::DI::OpaqueHandle<VkDevice>>();
        auto physicalDevice = m_diContainer->get<Wu::DI::OpaqueHandle<VkPhysicalDevice>>();
        auto surface = m_diContainer->get<Wu::DI::OpaqueHandle<VkSurfaceKHR>>();

        SwapChainSupportDetails swapChainSupport = querySwapChainSupport(physicalDevice->handle);

        VkSurfaceFormatKHR surfaceFormat = chooseSwapSurfaceFormat(swapChainSupport.formats);
        VkPresentModeKHR presentMode = chooseSwapPresentMode(swapChainSupport.presentModes);
        VkExtent2D extent = chooseSwapExtent(swapChainSupport.capabilities);

        uint32_t imageCount = swapChainSupport.capabilities.minImageCount + 1;
        if (swapChainSupport.capabilities.maxImageCount > 0 &&
            imageCount > swapChainSupport.capabilities.maxImageCount) {
            imageCount = swapChainSupport.capabilities.maxImageCount;
        }

        VkSwapchainCreateInfoKHR createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
        createInfo.surface = surface->handle;
        createInfo.minImageCount = imageCount;
        createInfo.imageFormat = surfaceFormat.format;
        createInfo.imageColorSpace = surfaceFormat.colorSpace;
        createInfo.imageExtent = extent;
        createInfo.imageArrayLayers = 1;
        createInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT;

        QueueFamilyIndices indices = findQueueFamilies(physicalDevice->handle);
        uint32_t queueFamilyIndices[] = {indices.graphicsFamily, indices.presentFamily};

        if (indices.graphicsFamily != indices.presentFamily) {
            createInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
            createInfo.queueFamilyIndexCount = 2;
            createInfo.pQueueFamilyIndices = queueFamilyIndices;
        } else {
            createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
        }

        createInfo.preTransform = swapChainSupport.capabilities.currentTransform;
        createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
        createInfo.presentMode = presentMode;
        createInfo.clipped = VK_TRUE;

        createInfo.oldSwapchain = VK_NULL_HANDLE;

        if (vkCreateSwapchainKHR(device->handle, &createInfo, nullptr, &m_swapChain) != VK_SUCCESS) {
            throw std::runtime_error("failed to create swap chain!");
        }

        vkGetSwapchainImagesKHR(device->handle, m_swapChain, &imageCount, nullptr);
        m_swapChainImages.resize(imageCount);
        vkGetSwapchainImagesKHR(device->handle, m_swapChain, &imageCount, m_swapChainImages.data());

        m_swapChainImageFormat = surfaceFormat.format;

        m_diContainer->Register(std::make_shared<Wu::DI::OpaqueHandle<VkExtent2D>>(extent));
    }

// In Vulkan.cpp
    VkSurfaceFormatKHR Vulkan::chooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR> &availableFormats) {
        for (const auto &availableFormat: availableFormats) {
            if (availableFormat.format == VK_FORMAT_B8G8R8A8_SRGB &&
                availableFormat.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
                return availableFormat;
            }
        }
        return availableFormats[0];
    }

    VkPresentModeKHR Vulkan::chooseSwapPresentMode(const std::vector<VkPresentModeKHR> &availablePresentModes) {
        for (const auto &availablePresentMode: availablePresentModes) {
            if (availablePresentMode == VK_PRESENT_MODE_MAILBOX_KHR) {
                return availablePresentMode;
            }
        }
        return VK_PRESENT_MODE_FIFO_KHR;
    }

    VkExtent2D Vulkan::chooseSwapExtent(const VkSurfaceCapabilitiesKHR &capabilities) {
        if (capabilities.currentExtent.width != UINT32_MAX) {
            return capabilities.currentExtent;
        } else {
            VkExtent2D actualExtent = {
                    static_cast<uint32_t>(m_windowParams->width),
                    static_cast<uint32_t>(m_windowParams->height)
            };
            actualExtent.width = std::clamp(actualExtent.width, capabilities.minImageExtent.width,
                                            capabilities.maxImageExtent.width);
            actualExtent.height = std::clamp(actualExtent.height, capabilities.minImageExtent.height,
                                             capabilities.maxImageExtent.height);
            return actualExtent;
        }
    }

    void
    Vulkan::createImage(uint32_t width, uint32_t height, VkFormat format, VkImageTiling tiling, VkImageUsageFlags usage,
                        VkMemoryPropertyFlags properties, VkImage &image, VkDeviceMemory &imageMemory) {
        VkImageCreateInfo imageInfo{};
        imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
        imageInfo.imageType = VK_IMAGE_TYPE_2D;
        imageInfo.extent.width = width;
        imageInfo.extent.height = height;
        imageInfo.extent.depth = 1;
        imageInfo.mipLevels = 1;
        imageInfo.arrayLayers = 1;
        imageInfo.format = format;
        imageInfo.tiling = tiling;
        imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        imageInfo.usage = usage;
        imageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
        imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

        auto device = m_diContainer->get<Wu::DI::OpaqueHandle<VkDevice>>();

        if (vkCreateImage(device->handle, &imageInfo, nullptr, &image) != VK_SUCCESS) {
            throw std::runtime_error("failed to create image!");
        }

        VkMemoryRequirements memRequirements;
        vkGetImageMemoryRequirements(device->handle, image, &memRequirements);

        VkMemoryAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocInfo.allocationSize = memRequirements.size;
        allocInfo.memoryTypeIndex = findMemoryType(memRequirements.memoryTypeBits, properties);

        if (vkAllocateMemory(device->handle, &allocInfo, nullptr, &imageMemory) != VK_SUCCESS) {
            throw std::runtime_error("failed to allocate image memory!");
        }

        vkBindImageMemory(device->handle, image, imageMemory, 0);
    }

    VkImageView Vulkan::createImageView(VkImage image, VkFormat format, VkImageAspectFlags aspectFlags) {
        VkImageViewCreateInfo viewInfo{};
        viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        viewInfo.image = image;
        viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        viewInfo.format = format;
        viewInfo.subresourceRange.aspectMask = aspectFlags;
        viewInfo.subresourceRange.baseMipLevel = 0;
        viewInfo.subresourceRange.levelCount = 1;
        viewInfo.subresourceRange.baseArrayLayer = 0;
        viewInfo.subresourceRange.layerCount = 1;

        auto device = m_diContainer->get<Wu::DI::OpaqueHandle<VkDevice>>();

        VkImageView imageView;
        if (vkCreateImageView(device->handle, &viewInfo, nullptr, &imageView) != VK_SUCCESS) {
            throw std::runtime_error("failed to create image view!");
        }

        return imageView;
    }

    VkCommandBuffer Vulkan::BeginSingleTimeCommands() {
        auto device = m_diContainer->get<Wu::DI::OpaqueHandle<VkDevice>>();
        auto commandPool = m_diContainer->get<Wu::DI::OpaqueHandle<VkCommandPool>>();

        VkCommandBufferAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        allocInfo.commandPool = commandPool->handle;
        allocInfo.commandBufferCount = 1;

        VkCommandBuffer commandBuffer;
        vkAllocateCommandBuffers(device->handle, &allocInfo, &commandBuffer);

        VkCommandBufferBeginInfo beginInfo{};
        beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

        vkBeginCommandBuffer(commandBuffer, &beginInfo);
        return commandBuffer;
    }

    void Vulkan::EndSingleTimeCommands(VkCommandBuffer commandBuffer) {
        auto device = m_diContainer->get<Wu::DI::OpaqueHandle<VkDevice>>();
        auto graphicsQueue = m_diContainer->get<Wudgine::Render::Vulkan::GraphicsQueueOpaqueHandle<VkQueue>>();
        auto commandPool = m_diContainer->get<Wu::DI::OpaqueHandle<VkCommandPool>>();

        vkEndCommandBuffer(commandBuffer);

        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &commandBuffer;

        vkQueueSubmit(graphicsQueue->handle, 1, &submitInfo, VK_NULL_HANDLE);
        vkQueueWaitIdle(graphicsQueue->handle);

        vkFreeCommandBuffers(device->handle, commandPool->handle, 1, &commandBuffer);
    }

    void
    Vulkan::transitionImageLayout(VkImage image, VkFormat format, VkImageLayout oldLayout, VkImageLayout newLayout) {
        VkCommandBuffer commandBuffer = BeginSingleTimeCommands();

        VkImageMemoryBarrier barrier{};
        barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
        barrier.oldLayout = oldLayout;
        barrier.newLayout = newLayout;
        barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.image = image;
        barrier.subresourceRange.baseMipLevel = 0;
        barrier.subresourceRange.levelCount = 1;
        barrier.subresourceRange.baseArrayLayer = 0;
        barrier.subresourceRange.layerCount = 1;

        // Определяем маски доступа и стадии пайплайна
        VkPipelineStageFlags sourceStage;
        VkPipelineStageFlags destinationStage;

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
        } else if (oldLayout == VK_IMAGE_LAYOUT_UNDEFINED &&
                   newLayout == VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL) {
            barrier.srcAccessMask = 0;
            barrier.dstAccessMask =
                    VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;

            sourceStage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
            destinationStage = VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
        } else if (oldLayout == VK_IMAGE_LAYOUT_UNDEFINED && newLayout == VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL) {
            barrier.srcAccessMask = 0;
            barrier.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;

            sourceStage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
            destinationStage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        } else if (oldLayout == VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL &&
                   newLayout == VK_IMAGE_LAYOUT_PRESENT_SRC_KHR) {
            barrier.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
            barrier.dstAccessMask = VK_ACCESS_MEMORY_READ_BIT; // Или 0, в зависимости от будущих операций


            sourceStage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
            destinationStage = VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT;
        }
            // TODO: Добавьте другие необходимые переходы здесь

        else {
            throw std::invalid_argument("unsupported layout transition!");
        }

        if (newLayout == VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL) {
            barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
            if (format == VK_FORMAT_D32_SFLOAT_S8_UINT || format == VK_FORMAT_D24_UNORM_S8_UINT) {
                barrier.subresourceRange.aspectMask |= VK_IMAGE_ASPECT_STENCIL_BIT;
            }
        } else {
            barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        }

        vkCmdPipelineBarrier(
                commandBuffer,
                sourceStage, destinationStage,
                0,
                0, nullptr,
                0, nullptr,
                1, &barrier
        );

//        EndSingleTimeCommands(commandBuffer);
    }

    uint32_t Vulkan::findMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties) const {
        auto physicalDevice = m_diContainer->get<Wu::DI::OpaqueHandle<VkPhysicalDevice>>();

        VkPhysicalDeviceMemoryProperties memProperties;
        vkGetPhysicalDeviceMemoryProperties(physicalDevice->handle, &memProperties);

        for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++) {
            if ((typeFilter & (1 << i)) && (memProperties.memoryTypes[i].propertyFlags & properties) == properties) {
                return i;
            }
        }

        throw std::runtime_error("failed to find suitable memory type!");
    }

    void Vulkan::createImageViews() {
        m_swapChainImageViews.resize(m_swapChainImages.size());

        for (size_t i = 0; i < m_swapChainImages.size(); i++) {
            m_swapChainImageViews[i] = createImageView(m_swapChainImages[i], m_swapChainImageFormat,
                                                       VK_IMAGE_ASPECT_COLOR_BIT);
        }
    }

// Здесь я добавил реализацию метода createShaderModule в ваш Vulkan.hpp/cpp
    VkShaderModule Vulkan::createShaderModule(const std::vector<char> &code) {
        auto device = m_diContainer->get<Wu::DI::OpaqueHandle<VkDevice>>();

        VkShaderModuleCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
        createInfo.codeSize = code.size();
        createInfo.pCode = reinterpret_cast<const uint32_t *>(code.data());

        VkShaderModule shaderModule;
        if (vkCreateShaderModule(device->handle, &createInfo, nullptr, &shaderModule) != VK_SUCCESS) {
            throw std::runtime_error("failed to create shader module!");
        }
        return shaderModule;
    }

}