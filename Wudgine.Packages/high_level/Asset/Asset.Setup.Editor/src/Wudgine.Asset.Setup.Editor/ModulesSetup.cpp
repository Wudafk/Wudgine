#include "Wudgine.Asset/AssetLoader.hpp"
#include "Wudgine.Asset.Texture.Editor/Module.hpp"
#include "Wudgine.Asset.Shader.Editor/Module.hpp"
#include "Wudgine.Asset.Material.Editor/Module.hpp"
#include "Wudgine.Asset.Mesh.Editor/Module.hpp"
#include <memory>

namespace Wudgine::Asset::Editor {
    void ModulesSetup(Wudgine::Asset::AssetLoader &assetLoader) {
        Wudgine::Asset::Texture::Editor::RegisterModule(assetLoader);
        Wudgine::Asset::Shader::Editor::RegisterModule(assetLoader);
        Wudgine::Asset::Material::Editor::RegisterModule(assetLoader);
        Wudgine::Asset::Mesh::Editor::RegisterModule(assetLoader);
    }
}