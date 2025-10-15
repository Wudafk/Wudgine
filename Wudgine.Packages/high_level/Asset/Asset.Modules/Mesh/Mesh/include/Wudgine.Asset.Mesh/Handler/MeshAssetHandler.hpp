#pragma once

#include "Wudgine.Asset/Handler/iAssetHandler.hpp"
#include "Wudgine.Asset.Mesh/Types/MeshId.hpp"
#include "Wudgine.Asset.Mesh/Types/MeshData.hpp"

namespace Wudgine::Asset::Mesh {

    using namespace Wudgine::Asset;

    class MeshAssetHandler final : public Wudgine::Asset::iAssetHandler {
    public:
        // Ключевое слово 'using' наследует все конструкторы базового класса
        // Теперь вам не нужно явно объявлять их
        using iAssetHandler::iAssetHandler;

        std::shared_ptr<Wudgine::Asset::iAsset> Load(const std::string& filePath, AssetRegistry &assetRegistry) override;
    private:
        MeshData LoadGltfData(const std::string& filePath);
        MeshData LoadJsonMesh(const std::string& filePath);
        std::shared_ptr<Wudgine::Asset::iAsset> LoadBinaryMesh(const std::string& filePath);
    };

}