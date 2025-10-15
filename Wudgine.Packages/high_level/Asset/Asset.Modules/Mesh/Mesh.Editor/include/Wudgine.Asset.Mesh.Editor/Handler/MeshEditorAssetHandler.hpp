#pragma once

#include "Wudgine.Asset.Editor/Handler/iEditorAssetHandler.hpp"
#include "Wudgine.Asset.Mesh/Handler/MeshAssetHandler.hpp"

namespace Wudgine::Asset::Mesh::Editor {
class MeshEditorAssetHandler final : public Wudgine::Asset::Editor::iEditorAssetHandler<Wudgine::Asset::Mesh::MeshAssetHandler> {
    public:
        bool Save(const std::string& filePath, const std::shared_ptr<Wudgine::Asset::iAsset>& asset) override { return true;}
    };
}