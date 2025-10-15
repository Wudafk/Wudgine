#include "Wudgine.Asset.Setup/ModulesSetup.hpp"
#include "Wudgine.Asset.Texture/Module.hpp"
#include "Wudgine.Asset.Shader/Module.hpp"
#include "Wudgine.Asset.Material/Module.hpp"
#include "Wudgine.Asset.Mesh/Module.hpp"
#include <memory>


namespace Wudgine::Asset {

    void ModulesSetup(Wudgine::Asset::AssetRegistry &assetRegistry) {
        DEBUG::Log("PRE PRE RegisterHandler.");

        Wudgine::Asset::Texture::RegisterModule(assetRegistry);
        Wudgine::Asset::Shader::RegisterModule(assetRegistry);
        Wudgine::Asset::Material::RegisterModule(assetRegistry);
        Wudgine::Asset::Mesh::RegisterModule(assetRegistry);
    }

}