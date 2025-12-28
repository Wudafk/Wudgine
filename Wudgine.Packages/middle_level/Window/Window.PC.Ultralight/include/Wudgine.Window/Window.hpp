#pragma once

#include <ECS/Entity/EntityManager.hpp>
#include <ECS/System/SystemManager.hpp>

#include "Wudgine.Window/iWindow.hpp"
#include <Ultralight/Ultralight.h>

#include "Wudgine.Graphics/systems/WebViewSystem.hpp"

#include "Wudgine.Render.Vulkan/iVulkanWindow.hpp"
// Включаем GLFW, но объявляем структуру, чтобы избежать полного включения в заголовок
struct GLFWwindow;

namespace Wudgine::Window {

    class Window : public iWindow, public Render::Vulkan::iVulkanWindow {
    public:
        Window(int width, int height, const char* title);
        ~Window() override;

        float getSystemDisplayScale() override;

        int GetWidth() override;
        int GetHeight() override;

        void Show() override;
        void Hide() override;
        void PollEvents() override;
        bool ShouldClose() override;
        void* GetNativeHandle() override;

        void SetFocus(bool focused) override;

        void SetEntityManager(std::shared_ptr<ECS::EntityManager> p_entityManager) override { m_entityManager = p_entityManager; }
        void SetSystemManager(std::shared_ptr<ECS::SystemManager> p_systemManager) override { m_systemManager = p_systemManager; }
        void RegisterViewportEntity(ECS::Entity viewportEntity) override {
            if (std::find(m_viewportEntities.begin(), m_viewportEntities.end(), viewportEntity) == m_viewportEntities.end()) {
                m_viewportEntities.push_back(viewportEntity);
            }
        }
        bool IsViewportRegistered(ECS::Entity entity) override {
            for (const auto& e : m_viewportEntities) {
                if (e == entity) return true;
            }
            return false;
        }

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

    protected:
        void* FindViewAtPoint(double xpos, double ypos, int& localX, int& localY) override;
    private:
        std::shared_ptr<ECS::EntityManager> m_entityManager = nullptr;
        std::shared_ptr<ECS::SystemManager> m_systemManager = nullptr;
        // Храним только те сущности, которые имеют WebView
        std::vector<ECS::Entity> m_viewportEntities;

        // Текущий View под курсором (для Hover эффектов)
        ultralight::View* m_lastHoveredView = nullptr;

        // Текущий View с фокусом клавиатуры (устанавливается кликом)
        ultralight::View* m_focusedView = nullptr;

        // View, захвативший мышь (для Drag & Drop)
        ultralight::View* m_capturedView = nullptr;
        float m_captureOriginX = 0.0f;
        float m_captureOriginY = 0.0f;

        GLFWwindow* m_glfwWindow = nullptr;

        ultralight::MouseEvent::Button getCurrentMouseButton(GLFWwindow* window);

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

        void UpdateMousePointer();
    };

} // namespace Wudgine::Window
