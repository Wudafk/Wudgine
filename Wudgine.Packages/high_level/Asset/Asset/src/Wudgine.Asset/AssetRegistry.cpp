#include "Wudgine.Asset/AssetRegistry.hpp"
#include "Debug/Debug.hpp"
#include <iostream>
#include <stdexcept>

#include "Wudgine.Asset/AssetLoader.hpp"

using namespace Wudgine::Asset;

AssetRegistry::AssetRegistry() : m_assetLoader(*this) {
}

// Теперь этот метод больше не нужен, так как выгрузкой занимается std::shared_ptr.
// void AssetRegistry::Unload(const AssetGUID& guid) {
//     m_loadedAssets.erase(guid);
// }
//
//// Вспомогательный метод для загрузки, который использует AssetLoader и кэширует результат.
//std::shared_ptr<iAsset> AssetRegistry::Load(const AssetGUID& guid) {
//    auto it = m_loadedAssets.find(guid);
//    if (it != m_loadedAssets.end() && it->second.use_count() > 0) {
//        std::cout << "Asset " << guid.ToString() << " is in cache. Returning existing instance." << std::endl;
//        return it->second;
//    }
//
//    auto pathIt = m_assetPaths.find(guid);
//    if (pathIt == m_assetPaths.end()) {
//        DEBUG::Throw("Asset with GUID " + guid.ToString() + " not registered.");
//    }
//
//    // Делегируем загрузку AssetLoader-у.
//    // AssetLoader теперь возвращает std::shared_ptr<iAsset>,
//    // а не конкретный тип.
//    std::shared_ptr<iAsset> asset = m_loader->Load(pathIt->second);
//    if (!asset) {
//        return nullptr;
//    }
//
//    // Помещаем в кэш. std::shared_ptr автоматически увеличит счетчик ссылок.
//    m_loadedAssets[guid] = asset;
//
//    return asset;
//}

//std::shared_ptr<iAsset> AssetRegistry::GetFromCache(const AssetGUID& guid) const {
//    auto it = m_loadedAssets.find(guid);
//    if (it != m_loadedAssets.end()) {
//        return it->second;
//    }
//    return nullptr;
//}

const std::string& AssetRegistry::GetAssetPath(const AssetGUID& guid) const {
    auto it = m_assetPaths.find(guid);
    if (it == m_assetPaths.end()) {
        DEBUG::Throw("[const std::string& AssetRegistry::GetAssetPath(const AssetGUID& guid) const] - Asset path not found for GUID: " + guid.ToString());
    }
    return it->second;
}

void AssetRegistry::RegisterAsset(const std::string& path) {
    AssetGUID guid = AssetGUID::FromPath(path);
    m_assetPaths[guid] = path;
    DEBUG::Log("[AssetRegistry::RegisterAsset] - Asset path = " + path + "; registered = " + guid.ToString());
}


std::shared_ptr<iAsset> AssetRegistry::GetFromCache(const AssetGUID& guid) const {
    auto it = m_loadedAssets.find(guid);
    if (it != m_loadedAssets.end()) {
        return it->second;
    }
    return nullptr;
}

std::shared_ptr<iAsset> AssetRegistry::TryGetFromCache(const AssetGUID& guid) const {
    auto asset = GetFromCache(guid);
    if (!asset) {
        // Если ассета нет, вызываем фатальную ошибку.
        DEBUG::Throw("Asset with GUID = " + guid.ToString() + " was not found in cache. It must be pre-loaded.");
    }
    return asset;
}