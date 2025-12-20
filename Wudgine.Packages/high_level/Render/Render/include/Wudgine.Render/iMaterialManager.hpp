#pragma once

#include "Wudgine.Asset.Material/Types/MaterialAsset.hpp"

namespace Wudgine::Render {
    using namespace Wudgine::Asset;

    class iMaterialManager {
    public:
        virtual void PrepareBuiltinAssets() = 0;
        virtual std::shared_ptr<Material::MaterialAsset> CreateMaterialForTexture(Texture::TextureId textureId, const std::string &prefix = "runtime://material_") = 0;

        virtual void PrepareMaterial(std::shared_ptr<const Wudgine::Asset::Material::MaterialAsset> material, bool isUI = false) = 0;
        virtual Wudgine::Asset::Material::MaterialId GetOrCreateUIMaterial() = 0;
        // virtual Wudgine::Asset::Material::MaterialId GetOrCreateCompositeMaterial() = 0;
//        virtual MaterialId CreateMaterial(const std::string &vertShaderPath, const std::string &fragShaderPath) = 0;
    };

}
