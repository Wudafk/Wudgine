#include "Wudgine.Asset.Mesh.Editor/Module.hpp"
#include "Wudgine.Asset.Mesh.Editor/Handler/MeshEditorAssetHandler.hpp"

namespace Wudgine::Asset::Mesh::Editor {
    void RegisterModule(Wudgine::Asset::AssetRegistry &assetRegistry) {
        assetRegistry.RegisterHandler<Wudgine::Asset::Mesh::Editor::MeshEditorAssetHandler>({".spv"});
    }
}