#pragma once

#include <unordered_set>

// Компонент-контейнер для хранения всех хешей разделяемых компонентов сущности


// Структура для хешей.
struct SharedComponentCollectionItem {
    size_t typeHash;
    size_t dataHash;

    // Определяем operator== как публичный член
    bool operator==(const SharedComponentCollectionItem& other) const {
        return typeHash == other.typeHash && dataHash == other.dataHash;
    }
};

// Хеш-функция для SharedComponentCollectionItem
struct SharedComponentCollectionItemHash {
    size_t operator()(const SharedComponentCollectionItem& item) const {
        size_t h1 = std::hash<size_t>{}(item.typeHash);
        size_t h2 = std::hash<size_t>{}(item.dataHash);
        return h1 ^ (h2 << 1);
    }
};

// Компонент-контейнер
struct SharedComponentCollection {
    std::unordered_set<SharedComponentCollectionItem, SharedComponentCollectionItemHash> sharedComponents;
};
