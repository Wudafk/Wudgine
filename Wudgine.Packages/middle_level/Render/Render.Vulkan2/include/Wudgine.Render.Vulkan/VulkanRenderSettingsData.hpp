#pragma once

#include <cstdint>
#include "DI/DIContainer.hpp"

namespace Wudgine::Render::Vulkan {

    class VulkanRenderSettingsData {
    public:
        VulkanRenderSettingsData(uint32_t maxFramesInFlight) : m_maxFramesInFlight(maxFramesInFlight) {}

        uint32_t GetMaxFramesInFlight() const {
            _w();
            return m_maxFramesInFlight;
        }

    private:
        uint32_t m_maxFramesInFlight;
    };

}