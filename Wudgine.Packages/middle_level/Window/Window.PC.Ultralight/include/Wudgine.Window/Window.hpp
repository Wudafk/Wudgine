#pragma once

#include "Wudgine.Window/iWindow.hpp"
#include <Ultralight/Ultralight.h>

#include "Wudgine.Render.Vulkan/iVulkanWindow.hpp"
// Включаем GLFW, но объявляем структуру, чтобы избежать полного включения в заголовок
struct GLFWwindow;

namespace Wudgine::Window {

    class Window : public iWindow, public Render::Vulkan::iVulkanWindow {
    public:
        Window(int width, int height, const char* title);
        ~Window() override;


        int GetWidth() override;
        int GetHeight() override;

        void Show() override;
        void Hide() override;
        void PollEvents() override;
        bool ShouldClose() override;
        void* GetNativeHandle() override;

        void SetInputHost(void* inputHost) override;
        void SetFocus(bool focused) override;

        /**
         * @brief Возвращает список обязательных расширений Vulkan для GLFW.
         * @return std::vector<const char*> Список имен расширений.
         */
        std::vector<const char*> GetRequiredVulkanExtensions() override;

        /**
         * @brief Создает поверхность Vulkan (VkSurfaceKHR) для окна GLFW с помощью glfwCreateWindowSurface.
         * * @param instance Экземпляр VkInstance, который будет привязан к поверхности.
         * @param allocator Указатель на VkAllocationCallbacks (может быть nullptr).
         * @param surface Указатель на VkSurfaceKHR, куда будет записан созданный объект поверхности.
         * @return VkResult Результат операции Vulkan.
         */
        VkResult CreateVulkanSurface(VkInstance instance,
                                     const VkAllocationCallbacks* allocator,
                                     VkSurfaceKHR* surface) override;
    private:
        GLFWwindow* m_glfwWindow = nullptr;
        ultralight::View* m_inputHost = nullptr; // Raw pointer для m_inputHost

        // Статические функции-колбэки GLFW
        static void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
        static void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
        static void cursor_pos_callback(GLFWwindow* window, double xpos, double ypos);
        static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
        static void character_callback(GLFWwindow* window, unsigned int codepoint);
        static void focus_callback(GLFWwindow* window, int focused);

        // Вспомогательная функция для получения модификаторов Ultralight
        static unsigned int getUltralightModifiers(int glfwMods);

        // Вспомогательная функция для преобразования клавиш GLFW в коды Ultralight/AppCore
        static unsigned int getUltralightKey(int glfwKey);
    };

} // namespace Wudgine::Window
