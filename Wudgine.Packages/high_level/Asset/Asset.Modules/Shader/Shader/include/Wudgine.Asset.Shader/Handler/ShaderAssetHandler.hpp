#pragma once

#include "Wudgine.Asset/Handler/iAssetHandler.hpp"
#include "Wudgine.Asset.Shader/Types/ShaderId.hpp"

namespace Wudgine::Asset::Shader {

    using namespace Wudgine::Asset;

    class ShaderAssetHandler final : public Wudgine::Asset::iAssetHandler {
    public:
        // Ключевое слово 'using' наследует все конструкторы базового класса
        // Теперь вам не нужно явно объявлять их
        using iAssetHandler::iAssetHandler;

        std::shared_ptr<Wudgine::Asset::iAsset> Load(const std::string& filePath, AssetRegistry &assetRegistry) override;
    };

}