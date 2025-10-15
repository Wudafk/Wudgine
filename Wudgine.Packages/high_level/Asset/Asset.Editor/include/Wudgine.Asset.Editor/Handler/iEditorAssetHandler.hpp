#pragma once

#include "Wudgine.Asset/Handler/iAssetHandler.hpp"
#include "BaseEditorAssetHandler.hpp"

namespace Wudgine::Asset::Editor {

// This is the public interface for the user to implement.
// It inherits from both the public runtime interface and the private editor base class.
    template<typename TRuntimeAssetHandler>
    class iEditorAssetHandler : public Wudgine::Asset::iAssetHandler, public BaseEditorAssetHandler<TRuntimeAssetHandler> {
    public:
        virtual ~iEditorAssetHandler() = default;

        std::shared_ptr<Wudgine::Asset::iAsset> Load(const std::string& filePath, AssetRegistry &assetRegistry) override {
            return this->m_runtimeAssetHandler->Load(filePath, assetRegistry);
        }

        // The user's only responsibility is to implement this Save method,
        // which is unique to the editor.
        virtual bool Save(const std::string& filePath, const std::shared_ptr<Wudgine::Asset::iAsset>& asset) = 0;
    };

}