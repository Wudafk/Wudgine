#pragma once

#include <memory>
#include <type_traits>

namespace Wudgine::Asset::Editor {

// This internal base class holds the runtime handler member and delegates loading.
// The user should not see this class.
    template<typename TRuntimeAssetHandler>
    class BaseEditorAssetHandler {
    protected:
        std::shared_ptr<TRuntimeAssetHandler> m_runtimeAssetHandler;

        BaseEditorAssetHandler() : m_runtimeAssetHandler(std::make_shared<TRuntimeAssetHandler>()) {}
    };

}