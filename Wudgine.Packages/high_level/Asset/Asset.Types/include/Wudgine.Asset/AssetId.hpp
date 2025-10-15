// AssetId.hpp
#pragma once

#include "AssetGUID.hpp"

namespace Wudgine::Asset {

// Базовый класс для всех типов ID ассетов
    class AssetId {
    protected:
        AssetGUID m_guid;

    public:
        AssetId() = default;

        explicit AssetId(const AssetGUID &guid) : m_guid(guid) {}

        virtual ~AssetId() = default;

        const AssetGUID &GetGUID() const {
            return m_guid;
        }

        // Операторы сравнения, необходимые для использования в std::map или unordered_map
        bool operator==(const AssetId &other) const {
            return m_guid == other.m_guid;
        }

        // Оператор меньше для std::map
        bool operator<(const AssetId &other) const {
            return m_guid < other.m_guid;
        }
    };

// ✅ Перегрузка оператора <<
    inline std::ostream& operator<<(std::ostream& os, const AssetId& id) {
        // Выводим строковое представление GUID
        os << id.GetGUID().ToString();
        return os;
    }
}

// Хешер для std::unordered_map
namespace std {
    template<>
    struct hash<Wudgine::Asset::AssetId> {
        size_t operator()(const Wudgine::Asset::AssetId &id) const {
            return hash<Wudgine::Asset::AssetGUID>()(id.GetGUID());
        }
    };
}

