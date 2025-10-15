#pragma once

#include <cstdint>

namespace Wudgine::Render::Vulkan {

    class VulkanFrameData {
    public:
        [[nodiscard]] const uint32_t GetCurrentImageIndex() const {
            return m_currentImageIndex;
        }
        void SetCurrentImageIndex(uint32_t currentImageIndex) {
            m_currentImageIndex = currentImageIndex;
        }
        [[nodiscard]] const uint32_t GetCurrentFrameIndex() const {
            return m_currentFrameIndex;
        }
        void SetCurrentFrameIndex(uint32_t currentFrameIndex) {
            m_currentFrameIndex = currentFrameIndex;
        }

//        VkCommandBuffer GetCommandBuffer() const {return m_commandBuffers[m_currentFrame];}

    private:
        uint32_t m_currentFrameIndex;
        uint32_t m_currentImageIndex;
    };

}