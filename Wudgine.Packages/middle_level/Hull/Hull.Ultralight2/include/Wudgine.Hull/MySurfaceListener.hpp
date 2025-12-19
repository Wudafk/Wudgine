#pragma once

#include <iostream>
#include <Ultralight/Ultralight.h>
#include "Wudgine.Shell/WudgineShell.hpp"

// 1. Создаем класс-слушатель для Surface
// Этот класс будет получать данные буфера
class MySurfaceListener : public ultralight::SurfaceListener {
public:
    MySurfaceListener(std::shared_ptr<Wudgine::Shell::WudgineShell> p_wudgineShell)
        : m_wudgineShell(p_wudgineShell) {}

    // Этот метод вызывается, когда содержимое Surface обновляется
    virtual void OnUpdate(ultralight::Surface* surface) override {
        // Проверяем, что Surface является BitmapSurface (для CPU-рендеринга)
        if (surface->is_bitmap()) {
            const ultralight::BitmapSurface* bitmap_surface =
                static_cast<const ultralight::BitmapSurface*>(surface);

            // 2. Получаем доступ к пиксельному буферу
            const ultralight::Bitmap& bitmap = bitmap_surface->bitmap();
            const void* buffer = bitmap.data();
            int width = bitmap.width();
            int height = bitmap.height();


            // 3. Передаем буфер в вашу функцию Vulkan
            // m_wudgineShell->UpdateCefTexture(buffer, width, height);

//            if (m_textureManager) {
//                m_textureManager->UpdateTextureBuffer(m_textureId, buffer, width, height);
//            }
        }
    }

    // Остальные методы-колбэки
    virtual void OnResize(ultralight::Surface* surface, uint32_t width, uint32_t height) override {}
    virtual void OnPaint(ultralight::Surface* surface) override {}
    virtual void OnDestroy(ultralight::Surface* surface) override {}

private:
    std::shared_ptr<Wudgine::Shell::WudgineShell> m_wudgineShell;
};
