#include "Wudgine.Asset.Texture.Editor/Module.hpp"
#include "Wudgine.Asset.Texture.Editor/Handler/TextureEditorAssetHandler.hpp"

namespace Wudgine::Asset::Texture::Editor {
    void RegisterModule(Wudgine::Asset::AssetRegistry &assetRegistry) {
        assetRegistry.RegisterHandler<Wudgine::Asset::Texture::Editor::TextureEditorAssetHandler>({".spv"});
    }
}