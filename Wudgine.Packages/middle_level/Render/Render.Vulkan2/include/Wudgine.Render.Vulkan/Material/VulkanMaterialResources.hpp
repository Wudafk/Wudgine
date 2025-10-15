#pragma once

#include <vector>
#include <unordered_map>
#include <array>
#include <string>
#include <memory>
#include <map>

#include "Wudgine.Render.Vulkan/VulkanTypes.hpp"
#include "Wudgine.Asset.Material/Types/MaterialAsset.hpp"


// Вспомогательная структура для кэширования ресурсов материала
struct VulkanMaterialResources {
    VkPipelineLayout pipelineLayout;
    mutable VkPipeline pipeline;
    VkDescriptorSetLayout descriptorSetLayout;
//    std::vector<VkDescriptorSet> descriptorSets;
    VkDescriptorPool descriptorPool;
    bool hasUbo;
    std::shared_ptr<const Wudgine::Asset::Material::MaterialAsset> materialAsset;
};