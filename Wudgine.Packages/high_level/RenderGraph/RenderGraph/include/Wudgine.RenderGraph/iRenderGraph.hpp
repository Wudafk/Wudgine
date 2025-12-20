#pragma once

#include <Wudgine.Asset.Texture/Types/TextureAsset.hpp>

#include "ECS/components/Camera.hpp"
#include "Wudgine.Render/Renderable.hpp"
#include "Wudgine.Render/UIRenderable.hpp"

namespace Wudgine::Graphics {
    struct Viewport;
}

namespace Wudgine::RenderGraph {
    class iRenderGraph {
    public:
        virtual ~iRenderGraph() = default;

        virtual void Clear() = 0;

        virtual void BeginFrame() = 0;

        virtual void Submit(const Wudgine::Render::Renderable &renderable) = 0;

        virtual void Submit(const Wudgine::Render::UIRenderable &renderable) = 0;

        virtual void RenderFrame(const ECS::Camera &camera, const Graphics::Viewport& viewportRect) = 0;
        virtual void Present() = 0;

        virtual void ExecuteViewportRender(
            const Wudgine::Graphics::Viewport& p_viewport,
            const ECS::Camera* camera,
            const Wudgine::Asset::Material::MaterialId webViewMaterialId
        ) = 0;


    };
}
