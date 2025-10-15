/*
Разделение ответственности: Задача VulkanMaterialManager — кэшировать и предоставлять статические, долгоживущие ресурсы, связанные с материалом, такие как VkPipeline, VkPipelineLayout и VkDescriptorSetLayout.
 */

#pragma once

#include <vector>
#include <unordered_map>
#include <array>
#include <string>
#include <memory>
#include <map>

#include "Wudgine.Render/iMaterialManager.hpp"
#include "Wudgine.Render/iTextureManager.hpp"
#include "Wudgine.Render.Vulkan/VulkanTypes.hpp"
#include "Wudgine.Render.Vulkan/Buffer/UniformBufferObject.hpp"
#include "Wudgine.Asset.Material/Types/MaterialAsset.hpp"
#include "Wudgine.Asset.Texture/Types/TextureId.hpp"
#include "Wudgine.Render.Vulkan/Pipeline/VulkanPipelineManager.hpp"
#include "Wudgine.Render.Vulkan/Texture/VulkanTextureManager.hpp" // ✅ НОВОЕ: Включение менеджера текстур
#include "VulkanMaterialResources.hpp" // ✅ НОВОЕ: Включение менеджера текстур
#include "../VulkanRenderSettingsData.hpp" // ✅ НОВОЕ: Включение менеджера текстур


namespace Wudgine::Render::Vulkan {
    using namespace Wudgine::Asset::Material;
    using namespace Wudgine::Asset::Texture;

    static const Wudgine::Asset::AssetGUID UI_MATERIAL_GUID = Wudgine::Asset::AssetGUID::FromPath(
            "engine_builtin_ui_material");
    static const Wudgine::Asset::AssetGUID UI_VERT_SHADER_GUID = Wudgine::Asset::AssetGUID::FromPath("ui.vert.spv");
    static const Wudgine::Asset::AssetGUID UI_FRAG_SHADER_GUID = Wudgine::Asset::AssetGUID::FromPath("ui.frag.spv");

    static const Wudgine::Asset::AssetGUID COMPOSITE_MATERIAL_GUID = Wudgine::Asset::AssetGUID::FromPath(
            "engine_builtin_composite_material");
    static const Wudgine::Asset::AssetGUID COMPOSITE_VERT_SHADER_GUID = Wudgine::Asset::AssetGUID::FromPath("composite.vert.spv");
    static const Wudgine::Asset::AssetGUID COMPOSITE_FRAG_SHADER_GUID = Wudgine::Asset::AssetGUID::FromPath("composite.frag.spv");

    class VulkanMaterialManager : public iMaterialManager {
    public:
        VulkanMaterialManager(
                std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice>> device,
                std::shared_ptr<Wu::DI::OpaqueHandle<VkRenderPass>> renderPass,
                std::shared_ptr<Wu::DI::OpaqueHandle<VkPhysicalDevice>> physicalDevice,
                std::shared_ptr<class Wudgine::Asset::AssetRegistry> assetRegistry,
                std::shared_ptr<VulkanPipelineManager> pipelineManager,
                std::shared_ptr<VulkanTextureManager> textureManager,
                std::shared_ptr<VulkanBufferManager> bufferManager,
                std::shared_ptr<class VulkanDescriptorPoolManager> descriptorPoolManager,
                std::shared_ptr<VulkanRenderSettingsData> renderSettingsData
                );

        CONSTRUCTOR_ARGS_NEW(Wudgine::Render::Vulkan::VulkanMaterialManager,
                         Wu::DI::OpaqueHandle<VkDevice>,
                         Wu::DI::OpaqueHandle<VkRenderPass>,
                         Wu::DI::OpaqueHandle<VkPhysicalDevice>,
                         class Wudgine::Asset::AssetRegistry,
                         Wudgine::Render::Vulkan::VulkanPipelineManager,
                         Wudgine::Render::Vulkan::VulkanTextureManager,
                         Wudgine::Render::Vulkan::VulkanBufferManager,
                         class Wudgine::Render::Vulkan::VulkanDescriptorPoolManager,
                         Wudgine::Render::Vulkan::VulkanRenderSettingsData
        );

        ~VulkanMaterialManager();

        void PrepareMaterial(std::shared_ptr<const MaterialAsset> material) override;

        PipelineConfiguration GetPipelineConfiguration(const MaterialAsset &materialAsset) const;

        VkPipeline GetOrCreatePipeline(const Asset::Material::MaterialId &materialId, VkRenderPass renderPass);


        const VulkanMaterialResources &GetMaterialResources(const MaterialId &materialId) const;

        Wudgine::Asset::Material::MaterialId GetOrCreateUIMaterial() override;
        Wudgine::Asset::Material::MaterialId GetOrCreateCompositeMaterial() override;

        void PrepareBuiltinAssets() override;
        const VkDescriptorSet& GetDescriptorSet(const MaterialId& materialId, uint32_t currentFrame);

        VkDescriptorSet AllocateAndUpdateDescriptorSet(
                MaterialId materialId,
                uint32_t currentFrame,
                VkBuffer uboBuffer,
                bool isUI = false);

    private:
        std::unordered_map<AssetGUID, VulkanMaterialResources> m_materials;
        std::vector<std::vector<VkDescriptorSet>> m_allocatedDescriptorSets;
        std::unordered_map<Asset::AssetGUID, std::unordered_map<VkRenderPass, VkPipeline>> m_pipelineCache;

        std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice>> m_device;
        std::shared_ptr<Wu::DI::OpaqueHandle<VkRenderPass>> m_renderPass;
        std::shared_ptr<Wu::DI::OpaqueHandle<VkPhysicalDevice>> m_physicalDevice;

        std::shared_ptr<class AssetRegistry> m_assetRegistry;
        std::shared_ptr<VulkanPipelineManager> m_pipelineManager;
        std::shared_ptr<VulkanTextureManager> m_textureManager;
        std::shared_ptr<VulkanBufferManager> m_bufferManager;
        std::shared_ptr<class VulkanDescriptorPoolManager> m_descriptorPoolManager; // ✅ НОВОЕ: Ссылка на менеджер пулов
        std::shared_ptr<VulkanRenderSettingsData> m_renderSettingsData;

        void createDescriptorSetLayout(VulkanMaterialResources &resources, const MaterialAsset &material);

        void PrepareUIMaterial();
        void PrepareCompositeMaterial();
    };
}
