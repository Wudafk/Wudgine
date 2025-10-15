#include "Wudgine.Asset.Material.Editor/Module.hpp"
#include "Wudgine.Asset.Material.Editor/Handler/MaterialEditorAssetHandler.hpp"

namespace Wudgine::Asset::Material::Editor {
    void RegisterModule(Wudgine::Asset::AssetRegistry &assetRegistry) {
        assetRegistry.RegisterHandler<Wudgine::Asset::Material::Editor::MaterialEditorAssetHandler>({".mat"});
    }
}