#include "Wudgine.Asset.Material/Module.hpp"
#include "Wudgine.Asset.Material/Handler/MaterialAssetHandler.hpp"

namespace Wudgine::Asset::Material {

    void RegisterModule(Wudgine::Asset::AssetRegistry &assetRegistry) {
        assetRegistry.RegisterHandler<Wudgine::Asset::Material::MaterialAssetHandler>({"mat"});
    }

}