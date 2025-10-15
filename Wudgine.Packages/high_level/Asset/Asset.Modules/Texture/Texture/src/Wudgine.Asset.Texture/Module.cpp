#include "Wudgine.Asset.Texture/Module.hpp"
#include "Wudgine.Asset.Texture/Handler/TextureAssetHandler.hpp"

namespace Wudgine::Asset::Texture {
void RegisterModule(Wudgine::Asset::AssetRegistry &assetRegistry) {
    assetRegistry.RegisterHandler<Wudgine::Asset::Texture::TextureAssetHandler>({"png"});
}
}
