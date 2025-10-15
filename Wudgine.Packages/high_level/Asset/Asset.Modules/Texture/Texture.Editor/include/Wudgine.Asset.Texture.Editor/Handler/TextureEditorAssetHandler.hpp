#pragma once

#include "Wudgine.Asset.Editor/Handler/iEditorAssetHandler.hpp"
#include "Wudgine.Asset.Texture/Handler/TextureAssetHandler.hpp"

namespace Wudgine::Asset::Texture::Editor {
class TextureEditorAssetHandler final : public Wudgine::Asset::Editor::iEditorAssetHandler<Wudgine::Asset::Texture::TextureAssetHandler> {
    public:
        bool Save(const std::string& filePath, const std::shared_ptr<Wudgine::Asset::iAsset>& asset) override {return true;}
    };
}