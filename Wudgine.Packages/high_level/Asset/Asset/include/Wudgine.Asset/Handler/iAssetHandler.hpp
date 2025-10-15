#pragma once

#include "Wudgine.Asset/iAsset.hpp"
#include "BaseAssetHandler.hpp"

namespace Wudgine::Asset {
class AssetRegistry;
class iAssetHandler : public BaseAssetHandler {
public:
    virtual ~iAssetHandler() = default;

    virtual std::shared_ptr<iAsset> Load(const std::string& filePath, AssetRegistry &assetRegistry) = 0;

protected:
};

}