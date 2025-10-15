#pragma once

#include "Wudgine.Asset/iShaderModule.hpp"
#include "Wudgine.Render.Vulkan/VulkanTypes.hpp"
#include <vector>
#include <stdexcept>

namespace Wudgine::Render::Vulkan {

    // Класс, который инкапсулирует VkShaderModule и реализует общий интерфейс
class VulkanShaderModule : public Wudgine::Asset::iShaderModule {
    public:
        // Конструктор, который принимает Vulkan-устройство и байт-код шейдера
        VulkanShaderModule(VkDevice device, const std::vector<char>& code);

        // Деструктор, который уничтожает VkShaderModule
        ~VulkanShaderModule() override;

        // Метод, который возвращает нативный хэндл для использования в Vulkan-специфичном коде
        void* GetNativeHandle() const override;

    private:
        // Указатель на логическое устройство, для которого был создан шейдер
        VkDevice m_device;

        // Хэндл модуля шейдера Vulkan
        VkShaderModule m_shaderModule;
    };
}