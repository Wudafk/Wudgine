#pragma once
#include "GraphPassBuilder.hpp"
#include <memory>
#include <vector>

class RenderGraphBuilder {
public:
    GraphPassBuilder& AddPass(const std::string& name) {
        m_passes.push_back(std::make_unique<GraphPassBuilder>(name));
        return *m_passes.back();
    }

    // Геттеры
    RenderGraphBlackboard& GetBlackboard() { return m_blackboard; }
    std::vector<std::unique_ptr<GraphPassBuilder>>& GetPasses() { return m_passes; }

private:
    RenderGraphBlackboard m_blackboard;
    std::vector<std::unique_ptr<GraphPassBuilder>> m_passes;
};