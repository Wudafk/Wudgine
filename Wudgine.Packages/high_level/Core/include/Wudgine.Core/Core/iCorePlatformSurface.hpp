#pragma once
#include <string>

namespace Wudgine::Core {
    /**
    * @brief Абстрактный интерфейс для управления окном и поверхностью.
     * * Предоставляет методы, которые нужны рендереру для инициализации.
     */
    class iCorePlatformSurface {
    public:
        virtual ~iCorePlatformSurface() = default;

        /** @brief Создает окно/Canvas. */
        virtual bool Init(int width, int height, const std::string& title) = 0;

        /** @brief Очистка ресурсов. */
        virtual void Cleanup() = 0;

        /** @brief Получает нативный указатель на окно (для WGPU/Vulkan). */
        virtual void* GetNativeWindow() const = 0;

        /** @brief Обработка событий платформы (например, SDL). */
        virtual bool HandleEvents() = 0;

        /** @brief Получает размеры окна. */
        virtual void GetSize(int& width, int& height) const = 0;

        /** @brief Проверка, должен ли цикл приложения продолжаться. */
        virtual bool IsRunning() const = 0;
    };
}