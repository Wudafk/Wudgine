#include "Wudgine.Asset.Material/Handler/MaterialAssetHandler.hpp"
#include <nlohmann/json.hpp>
#include <fstream>
#include <glm/glm.hpp>
#include "Wudgine.Asset/AssetUtility.hpp"
#include "Wudgine.Asset/AssetRegistry.hpp"
#include "Wudgine.Asset.Shader/Types/ShaderAsset.hpp"
#include "Wudgine.Asset.Texture/Types/TextureAsset.hpp"
#include "Wudgine.Asset.Material/Types/MaterialAsset.hpp"
#include "Debug/Debug.hpp"

namespace Wudgine::Asset::Material {

    std::shared_ptr<Wudgine::Asset::iAsset> MaterialAssetHandler::Load(const std::string& filePath, AssetRegistry &assetRegistry) {
//        try {
            nlohmann::json j = LoadJsonFromFile(filePath);

            AssetGUID guid = AssetGUID::FromPath(filePath);
            auto material = std::make_shared<Wudgine::Asset::Material::MaterialAsset>(guid);

            // 1. Десериализация путей к шейдерам
            if (j.contains("vertShaderPath")) {
                std::string shaderPath = j["vertShaderPath"].get<std::string>();
                material->vertShader = assetRegistry.GetOrLoad<Wudgine::Asset::Shader::ShaderAsset>(shaderPath);
            }
            if (j.contains("fragShaderPath")) {
                std::string shaderPath = j["fragShaderPath"].get<std::string>();
                material->fragShader = assetRegistry.GetOrLoad<Wudgine::Asset::Shader::ShaderAsset>(shaderPath);
            }

            // 2. Десериализация свойств PBR
            if (j.contains("pbrMetallicRoughness")) {
                const auto& pbr = j["pbrMetallicRoughness"];

                if (pbr.contains("baseColorFactor")) {
                    const auto& color = pbr["baseColorFactor"];
                    material->baseColorFactor = glm::vec4(color[0], color[1], color[2], color[3]);
                }
                if (pbr.contains("metallicFactor")) {
                    material->metallicFactor = pbr["metallicFactor"].get<float>();
                }
                if (pbr.contains("roughnessFactor")) {
                    material->roughnessFactor = pbr["roughnessFactor"].get<float>();
                }


                // ✅ ДОБАВЛЯЕМ ЛОГИКУ ДЛЯ ЗАГРУЗКИ ТЕКСТУРЫ
                if (pbr.contains("baseColorTexture")) {
                    // Получаем путь к текстуре из JSON
                    std::string texturePath = pbr["baseColorTexture"]["uri"].get<std::string>();
                    // Регистрируем и получаем ассет текстуры через AssetRegistry
                    DEBUG::Log("1 - [MaterialAssetHandler::Load] texturePath = " + texturePath);
                    auto texture = assetRegistry.GetOrLoad<Wudgine::Asset::Texture::TextureAsset>(texturePath);
                    DEBUG::Log("2 - [MaterialAssetHandler::Load]");
                    material->AddTexture("baseColorTexture", texture); // ✅ Правильный подход
                }
//                // ✅ ДИНАМИЧЕСКАЯ ЗАГРУЗКА ТЕКСТУР ИЗ PBR-секции
//                if (pbr.contains("baseColorTexture") && pbr["baseColorTexture"].contains("uri")) {
//                    std::string texturePath = pbr["baseColorTexture"]["uri"].get<std::string>();
//                    material->AddTexturePath("baseColorTexture", texturePath);
//                }
                if (pbr.contains("metallicRoughnessTexture") && pbr["metallicRoughnessTexture"].contains("uri")) {
                    std::string texturePath = pbr["metallicRoughnessTexture"]["uri"].get<std::string>();
                    auto texture = assetRegistry.GetOrLoad<Wudgine::Asset::Texture::TextureAsset>(texturePath);
                    material->AddTexture("metallicRoughnessTexture", texture);
                }
            }

            // ✅ ДИНАМИЧЕСКАЯ ЗАГРУЗКА ДРУГИХ ТЕКСТУР
            if (j.contains("normalTexture") && j["normalTexture"].contains("uri")) {
                std::string texturePath = j["normalTexture"]["uri"].get<std::string>();
                auto texture = assetRegistry.GetOrLoad<Wudgine::Asset::Texture::TextureAsset>(texturePath);
                material->AddTexture("normalTexture", texture);
            }
            if (j.contains("occlusionTexture") && j["occlusionTexture"].contains("uri")) {
                std::string texturePath = j["occlusionTexture"]["uri"].get<std::string>();
                auto texture = assetRegistry.GetOrLoad<Wudgine::Asset::Texture::TextureAsset>(texturePath);
                material->AddTexture("occlusionTexture", texture);
            }
            if (j.contains("emissiveTexture") && j["emissiveTexture"].contains("uri")) {
                std::string texturePath = j["emissiveTexture"]["uri"].get<std::string>();
                auto texture = assetRegistry.GetOrLoad<Wudgine::Asset::Texture::TextureAsset>(texturePath);
                material->AddTexture("emissiveTexture", texture);
            }

            // 3. Десериализация других свойств
            if (j.contains("normalScale")) {
                material->normalScale = j["normalScale"].get<float>();
            }
            if (j.contains("emissiveFactor")) {
                const auto& color = j["emissiveFactor"];
                material->emissiveFactor = glm::vec3(color[0], color[1], color[2]);
            }
            if (j.contains("doubleSided")) {
                material->doubleSided = j["doubleSided"].get<bool>();
            }
            if (j.contains("alphaMode")) {
                std::string alphaModeStr = j["alphaMode"].get<std::string>();
                if (alphaModeStr == "BLEND") {
                    material->alphaMode = MaterialAsset::AlphaMode::BLEND;
                } else if (alphaModeStr == "MASK") {
                    material->alphaMode = MaterialAsset::AlphaMode::MASK;
                } else {
                    material->alphaMode = MaterialAsset::AlphaMode::OPAQUE;
                }
            }
            if (j.contains("alphaCutoff")) {
                material->alphaCutoff = j["alphaCutoff"].get<float>();
            }

            if (j.contains("uniformBuffer")) {
                if (j["uniformBuffer"].get<std::string>() == "Dynamic") {
                    material->SetUboType(UboType::Dynamic);
                } else {
                    material->SetUboType(UboType::Static);
                }
            } else {
                material->SetUboType(UboType::None);
            }
            return material;
//        } catch (const nlohmann::json::exception& e) {
//            DEBUG_FATAL_ERROR("Failed to parse JSON for material '" + filePath + "': " + std::string(e.what()), nullptr);
//        } catch (const std::exception& e) {
//            DEBUG_FATAL_ERROR("Failed to load material from file '" + filePath + "': " + std::string(e.what()), nullptr);
//        }
        return nullptr;
    }
}