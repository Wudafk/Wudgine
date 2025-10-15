#include "Wudgine.Asset.Shader.Editor/Module.hpp"
#include "Wudgine.Asset.Shader.Editor/Handler/ShaderEditorAssetHandler.hpp"

using namespace Wudgine::Asset::Shader::Editor;

void RegisterModule(Wudgine::Asset::AssetRegistry &assetRegistry) {
    assetRegistry.RegisterHandler<Wudgine::Asset::Shader::Editor::ShaderEditorAssetHandler>({".spv"});
}
