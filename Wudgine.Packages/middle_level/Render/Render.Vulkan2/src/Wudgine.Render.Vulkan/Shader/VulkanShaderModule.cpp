#include "Wudgine.Render.Vulkan/Shader/VulkanShaderModule.hpp"
#include "Debug/Debug.hpp" // Используем вашу библиотеку для логирования

namespace Wudgine::Render::Vulkan {

    VulkanShaderModule::VulkanShaderModule(VkDevice device, const std::vector<char>& code)
            : m_device(device), m_shaderModule(VK_NULL_HANDLE) {

        // Заполняем структуру для создания модуля шейдера
        VkShaderModuleCreateInfo createInfo = {};
        createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
        createInfo.codeSize = code.size();
        createInfo.pCode = reinterpret_cast<const uint32_t*>(code.data());

        // Создаем модуль шейдера
        if (vkCreateShaderModule(m_device, &createInfo, nullptr, &m_shaderModule) != VK_SUCCESS) {
            DEBUG::Throw("Failed to create shader module!");
        }

        DEBUG::Log("Shader module created successfully.");
    }

    VulkanShaderModule::~VulkanShaderModule() {
        if (m_shaderModule != VK_NULL_HANDLE) {
            // Уничтожаем модуль шейдера при удалении объекта
            vkDestroyShaderModule(m_device, m_shaderModule, nullptr);
            DEBUG::Log("Shader module destroyed.");
        }
    }

    void* VulkanShaderModule::GetNativeHandle() const {
        return reinterpret_cast<void*>(m_shaderModule);
    }
}