#pragma once

#include "Wudgine.Asset/Handler/iAssetHandler.hpp"

namespace Wudgine::Asset::Texture {

    using namespace Wudgine::Asset;

    class TextureAssetHandler final : public Wudgine::Asset::iAssetHandler {
    public:
        // Ключевое слово 'using' наследует все конструкторы базового класса
        // Теперь вам не нужно явно объявлять их
        using iAssetHandler::iAssetHandler;

        std::shared_ptr<Wudgine::Asset::iAsset> Load(const std::string& filePath, AssetRegistry &assetRegistry) override;
    };

}