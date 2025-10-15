#pragma once

#include "Wudgine.Asset/iAsset.hpp"
#include "Wudgine.Asset/Handler/iAssetHandler.hpp"
#include <string>
#include <memory>
#include <unordered_map>

namespace Wudgine::Asset {

    class AssetRegistry;
    class AssetLoader {
    public:
        AssetLoader(AssetRegistry &p_assetRegistry) : m_assetRegistry(p_assetRegistry) {};

        template<typename T>
        void RegisterHandler(const std::vector<std::string>& extensions) {
            // Check if T inherits from iAssetHandler
            static_assert(std::is_base_of<iAssetHandler, T>::value, "T must be derived from iAssetHandler");

            auto handler = std::make_shared<T>();
            for (const auto& ext : extensions) {
                DEBUG::Log("RegisterHandler: ext = " + ext);
                m_handlers[ext] = handler;
            }
        }

        // Главный метод для загрузки любого ассета
        std::shared_ptr<Wudgine::Asset::iAsset> Load(const std::string& path);

    private:
        std::unordered_map<std::string, std::shared_ptr<iAssetHandler>> m_handlers;
        AssetRegistry &m_assetRegistry;

        // Вспомогательный метод для получения расширения из пути
        std::string getFileExtension(const std::string& path) const;
    };

}