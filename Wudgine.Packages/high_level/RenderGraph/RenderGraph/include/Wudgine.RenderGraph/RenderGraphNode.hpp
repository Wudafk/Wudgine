#pragma once

#include <vector>
#include <string>
#include <memory>
#include "RenderGraphResource.hpp"
#include "RenderGraphContext.hpp"

namespace Wudgine::RenderGraph {

// Абстрактный интерфейс для ноды рендер-графа.
// Каждая конкретная нода должна наследоваться от него.
    class RenderGraphNode {
    public:
        virtual ~RenderGraphNode() = default;

        virtual void Execute(const RenderGraphContext &context) = 0;

        virtual const std::vector<RenderGraphResource> &GetInputResources() const = 0;

        virtual const std::vector<RenderGraphResource> &GetOutputResources() const = 0;
    };

}