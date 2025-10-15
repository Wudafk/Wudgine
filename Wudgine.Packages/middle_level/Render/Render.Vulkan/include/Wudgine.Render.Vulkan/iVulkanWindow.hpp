#pragma once
#include <vector>

#include "vulkan/vulkan_core.h"

namespace Wudgine::Render::Vulkan {
    class iVulkanWindow {
    public:
        ~iVulkanWindow() = default;
        /**
         * @brief Возвращает список обязательных расширений Vulkan для GLFW.
         * @return std::vector<const char*> Список имен расширений.
         */
        virtual std::vector<const char*> GetRequiredVulkanExtensions() = 0;

        /**
         * @brief Создает поверхность Vulkan (VkSurfaceKHR) для окна GLFW с помощью glfwCreateWindowSurface.
         * * @param instance Экземпляр VkInstance, который будет привязан к поверхности.
         * @param allocator Указатель на VkAllocationCallbacks (может быть nullptr).
         * @param surface Указатель на VkSurfaceKHR, куда будет записан созданный объект поверхности.
         * @return VkResult Результат операции Vulkan.
         */
        virtual VkResult CreateVulkanSurface(VkInstance instance,
                                     const VkAllocationCallbacks* allocator,
                                     VkSurfaceKHR* surface) = 0;
    };
}
