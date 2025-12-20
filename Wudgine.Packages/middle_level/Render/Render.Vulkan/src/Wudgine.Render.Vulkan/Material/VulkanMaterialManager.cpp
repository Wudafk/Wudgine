/*
Разделение ответственности: Задача VulkanMaterialManager — кэшировать и предоставлять статические, долгоживущие ресурсы, связанные с материалом, такие как VkPipeline, VkPipelineLayout и VkDescriptorSetLayout.
 */

#include "Wudgine.Render.Vulkan/Material/VulkanMaterialManager.hpp"
#include <stdexcept>
#include <iostream>
#include <fstream>
#include <array>
#include <vector>
#include <cstring>

#include "Wudgine.Render.Vulkan/Pipeline/VulkanPipelineManager.hpp"
#include "Wudgine.Asset/AssetRegistry.hpp"
#include "Wudgine.Asset.Material/Types/MaterialAsset.hpp"
#include "Wudgine.Asset/Vertex.hpp"
#include "Wudgine.Render.Vulkan/Buffer/UniformBufferObject.hpp"
#include "Wudgine.Render.Vulkan/Buffer/VulkanBufferManager.hpp"
#include "Debug/Debug.hpp"
#include "Wudgine.Render.Vulkan/VulkanTypes.hpp"
#include "Wudgine.Render.Vulkan/VulkanUtils.hpp"
#include "Wudgine.Render.Vulkan/Texture/VulkanTextureManager.hpp"
#include "Wudgine.Render.Vulkan/DescriptorPool/VulkanDescriptorPoolManager.hpp"

using namespace Wudgine::Render::Vulkan;
using namespace Wudgine::Asset::Material;
using namespace Wudgine::Asset;

VulkanMaterialManager::VulkanMaterialManager(
        std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice>> device,
        std::shared_ptr<Wu::DI::OpaqueHandle<VkRenderPass>> renderPass,
        std::shared_ptr<Wu::DI::OpaqueHandle<VkPhysicalDevice>> physicalDevice,
        std::shared_ptr<class AssetRegistry> assetRegistry,
        std::shared_ptr<VulkanPipelineManager> pipelineManager,
        std::shared_ptr<VulkanTextureManager> textureManager,
        std::shared_ptr<VulkanBufferManager> bufferManager,
        std::shared_ptr<class VulkanDescriptorPoolManager> descriptorPoolManager,
        std::shared_ptr<VulkanRenderSettingsData> renderSettingsData
) :
        m_device(device),
        m_renderPass(renderPass),
        m_physicalDevice(physicalDevice),
        m_assetRegistry(assetRegistry),
        m_pipelineManager(pipelineManager),
        m_textureManager(textureManager), // ✅ НОВОЕ: Инициализация
        m_bufferManager(bufferManager), // ✅ НОВОЕ: Инициализация
        m_descriptorPoolManager(descriptorPoolManager), // ✅ НОВОЕ: Инициализация
        m_renderSettingsData(renderSettingsData) {

    // Инициализируем внешний вектор размером, равным количеству кадров в полете
    uint32_t maxFrames = m_renderSettingsData->GetMaxFramesInFlight();
    m_allocatedDescriptorSets.resize(maxFrames);
}

VulkanMaterialManager::~VulkanMaterialManager() {
    for (auto const &[key, resources]: m_materials) {
        vkDestroyDescriptorPool(m_device->handle, resources.descriptorPool, nullptr);
        vkDestroyDescriptorSetLayout(m_device->handle, resources.descriptorSetLayout, nullptr);
        vkDestroyPipeline(m_device->handle, resources.pipeline, nullptr);
        vkDestroyPipelineLayout(m_device->handle, resources.pipelineLayout, nullptr);
    }
}


PipelineConfiguration VulkanMaterialManager::GetPipelineConfiguration(const MaterialAsset &materialAsset, bool isUI) const {
    _w();

    DEBUG::Log("[1:GetPipelineConfiguration]");

    // 2. Создаем конфигурацию пайплайна, используя данные из переданного объекта.
    PipelineConfiguration pipelineConfig = {};
//    pipelineConfig.vertShaderGUID = materialAsset.vertShader->getId().GetGUID();
//    pipelineConfig.fragShaderGUID = materialAsset.fragShader->getId().GetGUID();
//    pipelineConfig.alphaBlending = (materialAsset.alphaMode == MaterialAsset::AlphaMode::BLEND);
//    pipelineConfig.doubleSided = materialAsset.doubleSided;
//    // Временно жестко задаем, пока не будет более сложной логики.
//    pipelineConfig.depthTestEnable = true;
//    pipelineConfig.depthWriteEnable = true;
//    pipelineConfig.depthCompareOp = VK_COMPARE_OP_LESS_OR_EQUAL;

    pipelineConfig.vertShaderGUID = materialAsset.vertShader->getId().GetGUID();
    pipelineConfig.fragShaderGUID = materialAsset.fragShader->getId().GetGUID();

    if (isUI) {
        pipelineConfig.isUI = true;
        pipelineConfig.depthTestEnable = false;
        pipelineConfig.depthWriteEnable = false;
        pipelineConfig.doubleSided = true;//false
        pipelineConfig.depthCompareOp = VK_COMPARE_OP_ALWAYS;
    } else {
        pipelineConfig.doubleSided = materialAsset.doubleSided;
        pipelineConfig.depthTestEnable = true;
        pipelineConfig.depthWriteEnable = true;
        pipelineConfig.depthCompareOp = VK_COMPARE_OP_LESS;
    }

    if (materialAsset.alphaMode == MaterialAsset::AlphaMode::BLEND) {
        pipelineConfig.alphaBlending = true;
    } else {
        pipelineConfig.alphaBlending = false;
    }
    DEBUG::Log("[2:GetPipelineConfiguration]");
    DEBUG::Log("Configuring pipeline for material. AlphaMode: " + std::to_string((int)materialAsset.alphaMode));
    return pipelineConfig;
}

void VulkanMaterialManager::PrepareMaterial(std::shared_ptr<const MaterialAsset> materialAsset, bool isUI) {
    if (m_materials.count(materialAsset->getId().GetGUID())) {
        return; // Ресурсы для этого материала уже существуют
    }

    VulkanMaterialResources newResources;
    newResources.materialAsset = materialAsset;
    newResources.hasUbo = materialAsset->GetUboType() != UboType::None;

    // 1. Создание DescriptorSetLayout
    VkDescriptorSetLayout descriptorSetLayout;
    std::vector<VkDescriptorSetLayoutBinding> bindings;
    uint32_t binding = 0;

    // A. Добавляем UBO (если есть)
    if (newResources.hasUbo) {
        VkDescriptorSetLayoutBinding uboLayoutBinding{};
        uboLayoutBinding.binding = binding++;
        if (materialAsset->GetUboType() == UboType::Dynamic) {
            uboLayoutBinding.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC;
        } else { // Static UBO
            uboLayoutBinding.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        }
        uboLayoutBinding.descriptorCount = 1;
        uboLayoutBinding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        uboLayoutBinding.pImmutableSamplers = nullptr;
        bindings.push_back(uboLayoutBinding);
    }

    // B. Добавляем текстуры (если есть)
    for (const auto& pair : materialAsset->textures) {
        VkDescriptorSetLayoutBinding samplerLayoutBinding{};
        samplerLayoutBinding.binding = binding++;
        samplerLayoutBinding.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        samplerLayoutBinding.descriptorCount = 1;
        samplerLayoutBinding.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
        samplerLayoutBinding.pImmutableSamplers = nullptr;
        bindings.push_back(samplerLayoutBinding);
    }

    VkDescriptorSetLayoutCreateInfo layoutInfo{};
    layoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    layoutInfo.bindingCount = static_cast<uint32_t>(bindings.size());
    layoutInfo.pBindings = bindings.data();

    if (vkCreateDescriptorSetLayout(m_device->handle, &layoutInfo, nullptr, &descriptorSetLayout) != VK_SUCCESS) {
        throw std::runtime_error("Failed to create descriptor set layout!");
    }
    newResources.descriptorSetLayout = descriptorSetLayout;

    // 2. Создание PipelineLayout
    // PipelineManager::getPipelineLayout() позаботится о кэшировании
    newResources.pipelineLayout = m_pipelineManager->getPipelineLayout(newResources.descriptorSetLayout);


    // 3. Создание Graphics Pipeline
    PipelineConfiguration pipelineConfig = GetPipelineConfiguration(*materialAsset, isUI);

    // PipelineManager::getPipeline() позаботится о кэшировании
    newResources.pipeline = m_pipelineManager->getPipeline(pipelineConfig, newResources.pipelineLayout);

    for (const auto& pair : materialAsset->textures) {
        m_textureManager->PrepareTexture(pair.second);
    }

    // 4. Сохранение ресурсов в кэше менеджера
    m_materials[materialAsset->getId().GetGUID()] = newResources;
}

// ✅ НОВЫЙ МЕТОД: Динамическое создание лейаута
void VulkanMaterialManager::createDescriptorSetLayout(VulkanMaterialResources &resources, const MaterialAsset &material) {
    std::vector<VkDescriptorSetLayoutBinding> bindings;
    uint32_t currentBinding = 0;

    // 1. Добавляем UBO (Uniform Buffer Object)
    VkDescriptorSetLayoutBinding uboBinding{};
    uboBinding.binding = currentBinding++;
    if (material.getId().GetGUID() == UI_MATERIAL_GUID) {
        uboBinding.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    } else {
        uboBinding.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC;
    };
    uboBinding.descriptorCount = 1;
    uboBinding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT;
    bindings.push_back(uboBinding);

    // 2. Динамически добавляем все текстуры из материала
    for (const auto &pair: material.textures) {
        VkDescriptorSetLayoutBinding samplerBinding{};
        samplerBinding.binding = currentBinding++;
        samplerBinding.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        samplerBinding.descriptorCount = 1;
        samplerBinding.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
        bindings.push_back(samplerBinding);
    }

    VkDescriptorSetLayoutCreateInfo layoutInfo{};
    layoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    layoutInfo.bindingCount = static_cast<uint32_t>(bindings.size());
    layoutInfo.pBindings = bindings.data();

    if (vkCreateDescriptorSetLayout(m_device->handle, &layoutInfo, nullptr, &resources.descriptorSetLayout) != VK_SUCCESS) {
        throw std::runtime_error("failed to create descriptor set layout!");
    }
}

const VulkanMaterialResources& VulkanMaterialManager::GetMaterialResources(const MaterialId& materialId) const {
    auto it = m_materials.find(materialId.GetGUID());
    if (it == m_materials.end()) {
        throw std::runtime_error("Material resources not found for ID: " + materialId.GetGUID().ToString());
    }
    return it->second;
}

void VulkanMaterialManager::PrepareBuiltinAssets() {
    // Явно указываем пути к файлам для встроенных шейдеров
    std::string uiVertShaderPath = "/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/modules/Wudgine/demo/shaders/ui.vert.spv";
    std::string uiFragShaderPath = "/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/modules/Wudgine/demo/shaders/ui.frag.spv";
    std::string uiTexturePath = "/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/modules/Wudgine/demo/meshes/Cube/Cube_BaseColor2.png";
    DEBUG::Log("1 PrepareBuiltinAssets ");

    // Загружаем шейдеры
    auto uiVertShader = m_assetRegistry->GetOrLoad<ShaderAsset>(uiVertShaderPath);
    DEBUG::Log("2 PrepareBuiltinAssets ");

    auto uiFragShader = m_assetRegistry->GetOrLoad<ShaderAsset>(uiFragShaderPath);
    auto uiTexture = m_assetRegistry->GetOrLoad<TextureAsset>(uiTexturePath);
    uiTexture->format = Asset::Texture::TextureAsset::B8G8R8A8_UNORM;

    // Создаем UI-материал
    auto material = std::make_shared<Wudgine::Asset::Material::MaterialAsset>(UI_MATERIAL_GUID);
    material->SetUboType(Wudgine::Asset::Material::UboType::Static);
    material->alphaMode = Wudgine::Asset::Material::MaterialAsset::AlphaMode::BLEND;
    material->vertShader = uiVertShader;
    material->fragShader = uiFragShader;
    material->textures.emplace("uiTexture", uiTexture);
    DEBUG::Log("3 PrepareBuiltinAssets ");

    // Подготавливаем Vulkan-ресурсы для этого материала.
    PrepareMaterial(material, true);
    DEBUG::Log("4 PrepareBuiltinAssets ");

}


std::shared_ptr<Material::MaterialAsset> VulkanMaterialManager::CreateMaterialForTexture(TextureId textureId, const std::string &prefix) {
    // Явно указываем пути к файлам для встроенных шейдеров
    std::string uiVertShaderPath = "/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/modules/Wudgine/demo/shaders/ui.vert.spv";
    std::string uiFragShaderPath = "/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/modules/Wudgine/demo/shaders/ui.alpha.frag.spv";
    // std::string uiTexturePath = "/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/modules/Wudgine/demo/meshes/Cube/Cube_BaseColor2.png";
    DEBUG::Log("1 PrepareBuiltinAssets ");

    // Загружаем шейдеры
    auto uiVertShader = m_assetRegistry->GetOrLoad<ShaderAsset>(uiVertShaderPath);
    DEBUG::Log("2 PrepareBuiltinAssets ");

    auto uiFragShader = m_assetRegistry->GetOrLoad<ShaderAsset>(uiFragShaderPath);

    // auto textureAssetInstance = TextureAsset(textureId.GetGUID());
    // auto uiTexture = m_assetRegistry->Add<TextureAsset>(textureId.GetGUID(), std::move(textureAssetInstance));

    auto uiTexture = m_assetRegistry->Get<TextureAsset>(textureId.GetGUID());
    if (!uiTexture) {
        auto textureAssetInstance = TextureAsset(textureId.GetGUID());
        // textureAssetInstance.format = Asset::Texture::TextureAsset::B8G8R8A8_UNORM;
        textureAssetInstance.format = Asset::Texture::TextureAsset::R8G8B8A8_SRGB;
        uiTexture = m_assetRegistry->Add<TextureAsset>(textureId.GetGUID(), std::move(textureAssetInstance));
    }
    // auto uiTexture = m_assetRegistry->GetOrLoad<TextureAsset>(uiTexturePath);
    // uiTexture->format = Asset::Texture::TextureAsset::B8G8R8A8_UNORM;

    auto guid = Wudgine::Asset::AssetGUID::Generate(prefix); // Добавь такой метод в GUID

    // Создаем UI-материал
    // auto material = std::make_shared<Wudgine::Asset::Material::MaterialAsset>(guid);
    auto material = std::make_shared<Wudgine::Asset::Material::MaterialAsset>(guid);
    material->SetUboType(Wudgine::Asset::Material::UboType::Static);
    material->alphaMode = Wudgine::Asset::Material::MaterialAsset::AlphaMode::BLEND;
    material->vertShader = uiVertShader;
    material->fragShader = uiFragShader;
    material->textures.emplace("uiTexture", uiTexture);
    DEBUG::Log("3 PrepareBuiltinAssets ");

    // Подготавливаем Vulkan-ресурсы для этого материала.
    PrepareMaterial(material, true);
    DEBUG::Log("4 PrepareBuiltinAssets ");

    return material;
}


// ...

// В методе GetOrCreateUIMaterial() теперь просто ищем уже загруженный материал
Wudgine::Asset::Material::MaterialId VulkanMaterialManager::GetOrCreateUIMaterial() {
    auto it = m_materials.find(UI_MATERIAL_GUID);
    if (it != m_materials.end()) {
        return MaterialId(it->first);
    }

    // Если по какой-то причине он не был загружен при запуске, мы можем
    // здесь сгенерировать его ресурсы, но лучше, чтобы он был готов заранее.
    // ...
    throw std::runtime_error("UI material was not prepared!");
}

const VkDescriptorSet& VulkanMaterialManager::GetDescriptorSet(const MaterialId& materialId, uint32_t currentFrame) {
    _w();
    auto& resources = m_materials.at(materialId.GetGUID());
    _w();

    // 1. Получаем пул для текущего кадра от VulkanDescriptorPoolManager.
    VkDescriptorPool descriptorPool = m_descriptorPoolManager->GetPool(currentFrame);
    _w();

    VkDescriptorSetAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    allocInfo.descriptorPool = descriptorPool;
    allocInfo.descriptorSetCount = 1;
    allocInfo.pSetLayouts = &resources.descriptorSetLayout;
    _w();

    VkDescriptorSet descriptorSet;
    if (vkAllocateDescriptorSets(m_device->handle, &allocInfo, &descriptorSet) != VK_SUCCESS) {
        DEBUG::Throw("Failed to allocate descriptor set!");
    }
    _w();

    // 2. Обновляем дескриптор-сет, привязывая ресурсы.
    uint32_t currentBinding = 0;
    std::vector<VkWriteDescriptorSet> descriptorWrites;
    _w();

    // a. Привязываем Uniform Buffer Object, если он есть.
    if (resources.hasUbo) {
        // Получаем буфер UBO для текущего кадра
        VkBuffer uboBuffer = m_bufferManager->GetUboBuffer(currentFrame);
        VkDeviceSize bufferSize = m_bufferManager->GetAlignedUboSize();

        VkDescriptorBufferInfo bufferInfo{};
        bufferInfo.buffer = uboBuffer;
        bufferInfo.offset = 0;
        bufferInfo.range = bufferSize;

        VkWriteDescriptorSet uboWrite{};
        uboWrite.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        uboWrite.dstSet = descriptorSet;
        uboWrite.dstBinding = currentBinding++;
        uboWrite.dstArrayElement = 0;
        uboWrite.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC;
        uboWrite.descriptorCount = 1;
        uboWrite.pBufferInfo = &bufferInfo;

        descriptorWrites.push_back(uboWrite);
    }
    _w();

    // b. Привязываем текстуры.
    std::vector<VkDescriptorImageInfo> imageInfos; // Храним здесь, чтобы не было dangling pointers
    for (const auto& pair : resources.materialAsset->textures) {
    _w();

        const auto& textureAsset = pair.second;
        _w();

        const auto& textureId = textureAsset->getId();
        _w();

        VkImageView imageView = _w(m_textureManager->GetImageView(textureId));//TODO::!!
        _w();

        VkSampler sampler = _w(m_textureManager->GetSampler(textureId));
    _w();

        VkDescriptorImageInfo imageInfo{};
        imageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        imageInfo.imageView = imageView;
        imageInfo.sampler = sampler;
        imageInfos.push_back(imageInfo);
    _w();

        VkWriteDescriptorSet write{};
        write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        write.dstSet = descriptorSet;
        write.dstBinding = currentBinding++;
        write.dstArrayElement = 0;
        write.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        write.descriptorCount = 1;
        write.pImageInfo = &imageInfos.back();
    _w();

        descriptorWrites.push_back(write);
    _w();

    }
    _w();

    // 3. Обновляем дескриптор-сет
    if (!descriptorWrites.empty()) {
        vkUpdateDescriptorSets(m_device->handle, static_cast<uint32_t>(descriptorWrites.size()), descriptorWrites.data(), 0, nullptr);
    }
    _w();

    // 4. Добавляем созданный дескриптор-сет во временный кэш для текущего кадра
    //    и возвращаем ссылку на него.
    //    Этот кэш будет очищен в начале следующего кадра.
    m_allocatedDescriptorSets[currentFrame].push_back(descriptorSet);
//    _w();

    return descriptorSet;
}


void VulkanMaterialManager::ResetFrameDescriptorCache(uint32_t currentFrame) {
    m_allocatedDescriptorSets[currentFrame].clear();
}

// VulkanMaterialManager.cpp

VkDescriptorSet VulkanMaterialManager::AllocateAndUpdateDescriptorSet(
        MaterialId materialId,
        uint32_t currentFrame,
        VkBuffer uboBuffer,
        bool isUI) {

    // 1. Получаем пул для текущего кадра
    VkDescriptorPool currentFramePool = m_descriptorPoolManager->GetPool(currentFrame);

    // 2. Выделяем новый дескриптор-сет
    const auto& materialResources = GetMaterialResources(materialId);
    VkDescriptorSet descriptorSet;
    VkDescriptorSetAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    allocInfo.descriptorPool = currentFramePool;
    allocInfo.descriptorSetCount = 1;
    allocInfo.pSetLayouts = &materialResources.descriptorSetLayout;

    if (vkAllocateDescriptorSets(m_device->handle, &allocInfo, &descriptorSet) != VK_SUCCESS) {
        throw std::runtime_error("Failed to allocate descriptor set!");
    }

    // 3. Обновляем его данными
    std::vector<VkWriteDescriptorSet> descriptorWrites;
    std::vector<VkDescriptorImageInfo> imageInfos;

    // A. Обновление UBO
    VkDescriptorBufferInfo bufferInfo{};
    bufferInfo.buffer = uboBuffer;//m_bufferManager->GetUboBuffer(currentFrame);
    bufferInfo.offset = 0;
    bufferInfo.range = sizeof(UniformBufferObject);

    VkWriteDescriptorSet uboWrite{};
    uboWrite.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    uboWrite.dstSet = descriptorSet;
    uboWrite.dstBinding = 0;
    uboWrite.dstArrayElement = 0;
    if (isUI) {
        uboWrite.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    } else {
        uboWrite.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC;
    }
    uboWrite.descriptorCount = 1;
    uboWrite.pBufferInfo = &bufferInfo;
    descriptorWrites.push_back(uboWrite);

    // B. Обновление текстур
    // ✅ ИСПРАВЛЕНИЕ: Используем цикл для обработки всех текстур в материале
    uint32_t bindingIndex = 1; // Начинаем с биндинга 1
    for (const auto& pair : materialResources.materialAsset->textures) { // Предполагаем, что MaterialResources хранит vector<TextureId>
        const auto textureAsset = pair.second;
        const auto textureId = textureAsset->getId();
        VkDescriptorImageInfo imageInfo{};
        imageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        imageInfo.imageView = m_textureManager->GetImageView(textureId);
        imageInfo.sampler = m_textureManager->GetSampler(textureId);
        imageInfos.push_back(imageInfo);


        VkWriteDescriptorSet textureWrite{};
        textureWrite.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        textureWrite.dstSet = descriptorSet;
        textureWrite.dstBinding = bindingIndex++;
        textureWrite.dstArrayElement = 0;
        textureWrite.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        textureWrite.descriptorCount = 1;
        textureWrite.pImageInfo = &imageInfos.back(); // Указываем на последнюю добавленную информацию
        descriptorWrites.push_back(textureWrite);
    }

    // Выполняем запись
    vkUpdateDescriptorSets(m_device->handle, static_cast<uint32_t>(descriptorWrites.size()), descriptorWrites.data(), 0, nullptr);

    m_allocatedDescriptorSets[currentFrame].push_back(descriptorSet);

    return descriptorSet;
}

VkDescriptorSet VulkanMaterialManager::AllocateAndUpdateDescriptorSet(
    MaterialId materialId,
    uint32_t currentFrame,
    VkBuffer uboBuffer,
    bool isUI,
    Wudgine::Asset::Texture::TextureId externalTextureId // Добавляем этот параметр
) {

    // 1. Получаем пул для текущего кадра
    VkDescriptorPool currentFramePool = m_descriptorPoolManager->GetPool(currentFrame);

    // 2. Выделяем новый дескриптор-сет
    const auto& materialResources = GetMaterialResources(materialId);
    VkDescriptorSet descriptorSet;
    VkDescriptorSetAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    allocInfo.descriptorPool = currentFramePool;
    allocInfo.descriptorSetCount = 1;
    allocInfo.pSetLayouts = &materialResources.descriptorSetLayout;

    if (vkAllocateDescriptorSets(m_device->handle, &allocInfo, &descriptorSet) != VK_SUCCESS) {
        throw std::runtime_error("Failed to allocate descriptor set!");
    }

    // 3. Обновляем его данными
    std::vector<VkWriteDescriptorSet> descriptorWrites;
    std::vector<VkDescriptorImageInfo> imageInfos;

    // A. Обновление UBO
    VkDescriptorBufferInfo bufferInfo{};
    bufferInfo.buffer = uboBuffer;//m_bufferManager->GetUboBuffer(currentFrame);
    bufferInfo.offset = 0;
    bufferInfo.range = sizeof(UniformBufferObject);

    VkWriteDescriptorSet uboWrite{};
    uboWrite.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    uboWrite.dstSet = descriptorSet;
    uboWrite.dstBinding = 0;
    uboWrite.dstArrayElement = 0;
    if (isUI) {
        uboWrite.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    } else {
        uboWrite.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC;
    }
    uboWrite.descriptorCount = 1;
    uboWrite.pBufferInfo = &bufferInfo;
    descriptorWrites.push_back(uboWrite);

    // B. Обновление текстур
    // ✅ ИСПРАВЛЕНИЕ: Используем цикл для обработки всех текстур в материале
    uint32_t bindingIndex = 1; // Начинаем с биндинга 1

        VkDescriptorImageInfo imageInfo{};
        imageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        imageInfo.imageView = m_textureManager->GetImageView(externalTextureId);
        imageInfo.sampler = m_textureManager->GetSampler(externalTextureId);
        imageInfos.push_back(imageInfo);


        VkWriteDescriptorSet textureWrite{};
        textureWrite.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        textureWrite.dstSet = descriptorSet;
        textureWrite.dstBinding = bindingIndex++;
        textureWrite.dstArrayElement = 0;
        textureWrite.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        textureWrite.descriptorCount = 1;
        textureWrite.pImageInfo = &imageInfos.back(); // Указываем на последнюю добавленную информацию
        descriptorWrites.push_back(textureWrite);

    // Выполняем запись
    vkUpdateDescriptorSets(m_device->handle, static_cast<uint32_t>(descriptorWrites.size()), descriptorWrites.data(), 0, nullptr);

    return descriptorSet;
}