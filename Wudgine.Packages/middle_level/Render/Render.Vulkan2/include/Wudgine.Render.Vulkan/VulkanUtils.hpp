#pragma once

#include "Wudgine.Render.Vulkan/VulkanTypes.hpp"
#include "Wudgine.Core/RenderTypes.hpp"

namespace Wudgine::Render::Vulkan {
    using DepthCompareOp = Wudgine::Core::DepthCompareOp;

    class VulkanUtils {
    public:
        // Вспомогательная функция для перевода API-независимого типа в Vulkan-тип.
        VkCompareOp ToVulkanCompareOp(Wudgine::Core::DepthCompareOp op) {
            switch (op) {
                case DepthCompareOp::Never:
                    return VK_COMPARE_OP_NEVER;
                case DepthCompareOp::Less:
                    return VK_COMPARE_OP_LESS;
                case DepthCompareOp::Equal:
                    return VK_COMPARE_OP_EQUAL;
                case DepthCompareOp::LessOrEqual:
                    return VK_COMPARE_OP_LESS_OR_EQUAL;
                case DepthCompareOp::Greater:
                    return VK_COMPARE_OP_GREATER;
                case DepthCompareOp::NotEqual:
                    return VK_COMPARE_OP_NOT_EQUAL;
                case DepthCompareOp::GreaterOrEqual:
                    return VK_COMPARE_OP_GREATER_OR_EQUAL;
                case DepthCompareOp::Always:
                    return VK_COMPARE_OP_ALWAYS;
            }
        }

    };
}
