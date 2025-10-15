#include "Wudgine.Asset.Mesh/Module.hpp"
#include "Wudgine.Asset.Mesh/Handler/MeshAssetHandler.hpp"

namespace Wudgine::Asset::Mesh {

    void RegisterModule(Wudgine::Asset::AssetRegistry &assetRegistry) {
        assetRegistry.RegisterHandler<Wudgine::Asset::Mesh::MeshAssetHandler>({"mesh", "gltf"});
    }

}