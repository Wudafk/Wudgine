#pragma once

#include <memory>
#include "Wudgine.Asset/iAsset.hpp"
#include "Wudgine.Asset/AssetGUID.hpp"
#include "AssetRegistry.hpp"

namespace Wudgine::Asset::Runtime {

template<typename T>
class AssetHandle {
public:
    AssetHandle() = default;
    explicit AssetHandle(const AssetGUID& guid) : m_guid(guid) {}

    bool IsLoaded() const {
        return m_cached != nullptr;
    }

    const T& Get() const {
        LoadIfNeeded();
        return *m_cached;
    }

    T& GetMutable() {
        LoadIfNeeded();
        return *m_cached;
    }

    const AssetGUID& GetGUID() const {
        return m_guid;
    }

    // Перегрузка оператора -> для удобного доступа
    const T* operator->() const {
        return m_cached.get();
    }

    T* operator->() {
        return m_cached.get();
    }

private:
    AssetGUID m_guid;
    mutable std::shared_ptr<T> m_cached = nullptr;

    void LoadIfNeeded() const {
        if (!m_cached.get()) {
            // Предполагаем, что AssetRegistry::Get().Load() может
            // возвращать std::shared_ptr<iAsset>
            auto asset = AssetRegistry::Get().Load(m_guid);
            m_cached = std::dynamic_pointer_cast<T>(asset);
        }
    }
};

}