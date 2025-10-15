#include "Wudgine.Render.Vulkan/VulkanTypes.hpp"

struct MeshBuffers {
    VkBuffer vertexBuffer;
    VkDeviceMemory vertexBufferMemory;
    VkBuffer indexBuffer;
    VkDeviceMemory indexBufferMemory;
    uint32_t indexCount;
    // ... возможно, другие поля
};