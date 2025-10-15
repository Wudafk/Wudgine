#pragma once

#include <map>
#include "Wudgine.Asset/iAsset.hpp"
#include "Wudgine.Asset/AssetGUID.hpp"
#include "Wudgine.Math/Math.hpp"
#include "Wudgine.Core/RenderTypes.hpp"
#include <vector>
#include <string>
#include "MaterialId.hpp"
#include "Wudgine.Asset.Shader/Types/ShaderAsset.hpp"
#include "Wudgine.Asset.Texture/Types/TextureAsset.hpp"

namespace Wudgine::Asset::Material {
    enum class UboType {
        None,
        Static,
        Dynamic
    };

    using namespace Wudgine::Asset::Texture;
    using namespace Wudgine::Asset::Shader;

    struct MaterialAsset final : public Wudgine::Asset::iAsset {
    public:
        explicit MaterialAsset(Wudgine::Asset::AssetGUID guid) : id(guid) {}

        MaterialId id;

        [[nodiscard]] const MaterialId &getId() const override { return id; }

        std::string GetTypeName() const override { return "Material"; }

        void SetVertexShaderPath(std::shared_ptr<const ShaderAsset> &shader) { vertShader = shader; }
        void SetFragmentShaderPath(std::shared_ptr<const ShaderAsset> &shader) { fragShader = shader; }

        void AddTexture(const std::string &name, std::shared_ptr<const TextureAsset> texture) {
            textures.emplace(name, texture);
        }

        const std::unordered_map<std::string, std::shared_ptr<const TextureAsset>> &GetTextures() const { return textures; }

        void SetUboType(UboType p_uboType) { m_uboType = p_uboType; }
        UboType GetUboType() const { return m_uboType; }
        [[nodiscard]] bool HasUboDefinition() {return m_uboType != UboType::None;}

        // PBR параметры
        Math::vec4 baseColorFactor = glm::vec4(1.0f);
        float metallicFactor = 0.0f;
        float roughnessFactor = 1.0f;
        float normalScale = 1.0f;

        // Идентификатор шейдера.
        // Это ссылки на ассеты, которые должны быть загружены
        // AssetRegistry.Get().Load<Shader>(...)

        std::shared_ptr<const Wudgine::Asset::Shader::ShaderAsset> vertShader;
        std::shared_ptr<const Wudgine::Asset::Shader::ShaderAsset> fragShader;

        std::unordered_map<std::string, std::shared_ptr<const TextureAsset>> textures;

        // Дополнительные параметры
        Math::vec3 emissiveFactor = glm::vec3(0.0f);
        bool doubleSided = false;

        // Режимы прозрачности
        enum AlphaMode {
            OPAQUE,
            MASK,
            BLEND
        };
        AlphaMode alphaMode = OPAQUE;
        float alphaCutoff = 0.5f;

        // Теги и метаданные
        std::string name; // Имя материала из файла .mat
        std::vector<std::string> tags;

    private:
        UboType m_uboType;
    };

}
