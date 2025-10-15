// AssetLoader.cpp (Обновленный)

#include "Wudgine.Asset/AssetLoader.hpp"
#include "Wudgine.Asset/AssetUtility.hpp"
#include "Debug/Debug.hpp"

using namespace Wudgine::Asset;

std::shared_ptr<Wudgine::Asset::iAsset> AssetLoader::Load(const std::string& path) {
    std::string extension = AssetUtility::getFileExtension(path);
    auto it = m_handlers.find(extension);

    if (it == m_handlers.end()) {
        DEBUG::Throw("No asset handler registered for extension: " + extension + "; asset path = " + path);
    }

    return it->second->Load(path, m_assetRegistry);
}

// Теперь ваша вспомогательная функция ReadFile может быть частью BaseAssetHandler, а не AssetLoader.
// Ваш метод ReadFile [cite: 6] уже находится в файле.