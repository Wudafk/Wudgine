#include "Wudgine.Asset.Shader/Module.hpp"
#include "Wudgine.Asset.Shader/Handler/ShaderAssetHandler.hpp"

namespace Wudgine::Asset::Shader {

    void RegisterModule(Wudgine::Asset::AssetRegistry &assetRegistry) {
        assetRegistry.RegisterHandler<Wudgine::Asset::Shader::ShaderAssetHandler>({"spv"});
    }

}