#pragma once

#include "Wudgine.Asset.Editor/Handler/iEditorAssetHandler.hpp"
#include "Wudgine.Asset.Shader/Handler/ShaderAssetHandler.hpp"

namespace Wudgine::Asset::Shader::Editor {
class ShaderEditorAssetHandler final : public Wudgine::Asset::Editor::iEditorAssetHandler<Wudgine::Asset::Shader::ShaderAssetHandler> {
    public:
        bool Save(const std::string& filePath, const std::shared_ptr<Wudgine::Asset::iAsset>& asset) override { return true;}
    };
}