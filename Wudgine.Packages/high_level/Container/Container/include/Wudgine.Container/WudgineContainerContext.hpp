#pragma once

#include <functional>
#include "Wudgine.Render/iRenderer.hpp"
#include "Wudgine.RenderGraph/iRenderGraph.hpp"

using namespace Wudgine::Render;
using namespace Wudgine::RenderGraph;

class WudgineContainerContext {
public:
    ~WudgineContainerContext() = default;

    // Метод для вызова сохранённой лямбда-функции.
    virtual bool ShouldClose() {
        return false;
    }

    virtual void WindowUpdate() {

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