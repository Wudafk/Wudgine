#pragma once

#include <functional>
#include "Wudgine.Render/iRenderer.hpp"
#include "Wudgine.RenderGraph/iRenderGraph.hpp"
#include "Wudgine.Window/iWindow.hpp"

using namespace Wudgine::Render;
using namespace Wudgine::RenderGraph;
using namespace Wudgine::Window;

class WudgineContainerContext {
public:
    ~WudgineContainerContext() = default;

    // Метод для вызова сохранённой лямбда-функции.
    virtual bool ShouldClose() {
        return false;
    }

    virtual void WindowUpdate() {

    }

    virtual std::shared_ptr<iWindow> GetWindowPtr() {
        return nullptr;
    }

    virtual iWindow *GetWindow() {
        return nullptr;
    }

    virtual iRenderer *GetRenderer() {
        return nullptr;
    }

    virtual iRenderGraph *GetRenderGraph() {
        return nullptr;
    }

    virtual std::shared_ptr<iRenderer> GetRendererPtr() {
        return nullptr;
    }

    virtual std::shared_ptr<iRenderGraph> GetRenderGraphPtr() {
        return nullptr;
    }
};