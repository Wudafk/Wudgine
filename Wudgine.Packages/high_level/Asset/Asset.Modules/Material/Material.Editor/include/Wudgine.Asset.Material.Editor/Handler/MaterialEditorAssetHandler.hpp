#pragma once

#include "Wudgine.Asset.Editor/Handler/iEditorAssetHandler.hpp"
#include "Wudgine.Asset.Material/Handler/MaterialAssetHandler.hpp"

namespace Wudgine::Asset::Material::Editor {
class MaterialEditorAssetHandler final : public Wudgine::Asset::Editor::iEditorAssetHandler<Wudgine::Asset::Material::MaterialAssetHandler> {
    public:
        bool Save(const std::string& filePath, const std::shared_ptr<Wudgine::Asset::iAsset>& asset) override {return true;}
    };
}