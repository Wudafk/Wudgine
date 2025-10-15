#pragma once

#include "Wudgine.Asset/iAsset.hpp"
#include "Wudgine.Asset/AssetGUID.hpp"
#include "AssetLoader.hpp"
#include <memory>
#include <unordered_map>
#include <string>
#include <vector>
#include "DI/DIContainer.hpp"
#include "IsAsset.hpp"

namespace Wudgine::Asset {
    class AssetRegistry {
    public:
        static std::shared_ptr<AssetRegistry> GetShared() {
            auto container = Wu::DI::DIContainer::GetShared();
            return container->getOrCreate<AssetRegistry>();
        }

//        template<typename TAsset>
//        requires std::is_base_of_v<Wudgine::Asset::iAsset, TAsset>
//        std::shared_ptr<TAsset> Load(const std::string& path);

        template<typename TAsset, typename = std::enable_if_t<IsAsset<TAsset>>>
        std::shared_ptr<TAsset> Add(const AssetGUID guid, TAsset&& assetInstance) {
            auto asset = std::make_shared<TAsset>(std::move(assetInstance));
            m_loadedAssets.emplace(guid, asset);
            return asset;
        }

        template<typename TAsset, typename = std::enable_if_t<IsAsset<TAsset>>>
        std::shared_ptr<TAsset> Add(const AssetGUID guid, std::shared_ptr<TAsset> asset) {
            m_loadedAssets.emplace(guid, asset);
            return asset;
        }

        template<typename TAsset, typename = std::enable_if_t<IsAsset<TAsset>>>
        std::shared_ptr<TAsset> GetOrLoad(const std::string& path) {
            _w();
            std::cout << "(1) 2 AssetRegistry.Load" << std::endl;

            AssetGUID guid = GetOrRegisterAsset(path);
            auto it = m_loadedAssets.find(guid);
            if (it != m_loadedAssets.end()) {
                std::cout << "Asset " << guid.ToString() << " is already in cache. Returning existing instance." << std::endl;
                return std::dynamic_pointer_cast<TAsset>(it->second);
//                return it->second;
            }
            std::cout << "(2) 2 AssetRegistry.Load" << std::endl;

            auto pathIt = m_assetPaths.find(guid);
            if (pathIt == m_assetPaths.end()) {
                std::cout << "(2-1) 2 AssetRegistry.Load" << std::endl;

                DEBUG::Throw("Asset with GUID " + guid.ToString() + " not registered.");
            }
            std::cout << "(3) 2 AssetRegistry.Load" << std::endl;

            // Делегируем загрузку AssetLoader-у
            std::cout << "(3-1)  AssetRegistry.Load pathIt->second = " << pathIt->second<< std::endl;

            auto asset = _w(m_assetLoader.Load(pathIt->second));
            std::cout << "(4) 2 AssetRegistry.Load" << std::endl;
            if (!asset) {
                std::cout << "(4-1) 2 AssetRegistry.Load" << std::endl;
                return nullptr;
            }
            std::cout << "(5) 2 AssetRegistry.Load" << std::endl;

            m_loadedAssets[guid] = asset;
            std::cout << "(6) 2 AssetRegistry.Load: guid = " << guid.ToString() << "; path = " << path << std::endl;

            return std::dynamic_pointer_cast<TAsset>(asset);
//            return asset;
        }



        void Unload(const AssetGUID& guid);


//        std::shared_ptr<iAsset> GetAssetByGUID(const AssetGUID& guid) const;

        // "Небезопасное" получение, вызывает ошибку, если не найдено
        std::shared_ptr<iAsset> TryGetFromCache(const AssetGUID& guid) const;

        // Шаблонные версии
        template<typename TAsset, typename = std::enable_if_t<IsAsset<TAsset>>>
        std::shared_ptr<TAsset> TryGetFromCache(const AssetGUID& guid) const {
            _w();
            auto asset = TryGetFromCache(guid);
            return std::dynamic_pointer_cast<TAsset>(asset);
        }

        template<typename TAsset, typename = std::enable_if_t<IsAsset<TAsset>>>
        std::shared_ptr<TAsset> Get(const AssetGUID& guid) {
            _w();
            return _w(TryGetFromCache<TAsset>(guid));
//            std::cout << "(1) AssetRegistry.Load: guid = " << guid << std::endl;
//            std::cout << "(1) AssetRegistry.Load: guid.ToString() = " << guid.ToString() << std::endl;
//            auto res = GetOrLoad<TAsset>(guid.ToString());
//            std::cout << "(2) AssetRegistry.Load" << std::endl;
//            return res;
        }

        // Добавьте это, чтобы получить путь к файлу по GUID
        const std::string& GetAssetPath(const AssetGUID& guid) const;

        // Регистрация пути к ассету (обычно на этапе сборки или инициализации)
        void RegisterAsset(const std::string& path);

        AssetRegistry();
        AssetRegistry(const AssetRegistry&) = delete;


        template<typename T>
        void RegisterHandler(const std::vector<std::string>& extensions) {
            DEBUG::Log("Pre RegisterHandler.");
            m_assetLoader.RegisterHandler<T>(extensions);
        }
    private:

        AssetRegistry& operator=(const AssetRegistry&) = delete;

        AssetLoader m_assetLoader;

        std::unordered_map<AssetGUID, std::shared_ptr<iAsset>> m_loadedAssets;
        std::unordered_map<AssetGUID, std::string> m_assetPaths;

        std::shared_ptr<iAsset> GetFromCache(const AssetGUID& guid) const;

        AssetGUID GetOrRegisterAsset(const std::string& path) {
            AssetGUID guid = AssetGUID::FromPath(path);
            auto it = m_assetPaths.find(guid);
            if (it == m_assetPaths.end()) {
                RegisterAsset(path);
            }
            return guid;
        }
    };

}