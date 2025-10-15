#pragma once

#include "Wudgine.Render/iMeshManager.hpp"
#include "Wudgine.Render/iMaterialManager.hpp"
#include "DI/DIContainer.hpp"

namespace Wudgine::Render {

    class iRenderer {
    public:
        virtual ~iRenderer() = default;

        // Начало кадра (API-специфичные действия: сброс командного буфера, ожидание семафоров)
        virtual void BeginFrame() = 0;

        // Отправка команды отрисовки меша
        // Обратите внимание: теперь мы используем наши типобезопасные ID!
//    virtual void SubmitRenderable(MeshId meshId, MaterialId materialId, const Math::mat4& transform) = 0;

        // Отправка команды отрисовки интерфейса и т.д.
//    virtual void SubmitUI() = 0;

        // Конец кадра (API-специфичные действия: отправка команд, презентация изображения)
//        virtual void DrawFrame() = 0;

        virtual void EndFrame() = 0;

//        virtual void* GetCommandBuffer() = 0;
//        virtual iMeshManager* GetMeshManager() = 0;
//    virtual iMaterialManager* GetMaterialManager() = 0;

        virtual std::shared_ptr<Wu::DI::DIContainer> getDIContainer() = 0;

    };

}