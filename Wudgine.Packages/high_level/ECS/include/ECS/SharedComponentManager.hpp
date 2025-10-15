#pragma once

#include <unordered_map>
#include <memory>
#include <atomic>
#include <utility> // Для std::move, std::forward и std::piecewise_construct

#include "ECS/api/iSharedComponentData.hpp"

namespace ECS {

    struct SharedComponentEntry {
        std::unique_ptr<iSharedComponentData> p_data;
        std::atomic<size_t> p_refCount;
        std::type_index p_typeIndex;


        SharedComponentEntry(std::unique_ptr<iSharedComponentData> p_data, size_t p_refCount, std::type_index p_typeIndex)
                : p_data(std::move(p_data)), p_refCount(p_refCount), p_typeIndex(p_typeIndex) {}

        // Удаляем копирующий конструктор и оператор присваивания
        SharedComponentEntry(const SharedComponentEntry&) = delete;
        SharedComponentEntry& operator=(const SharedComponentEntry&) = delete;

        // Объявляем перемещающий конструктор и оператор присваивания по умолчанию
        SharedComponentEntry(SharedComponentEntry&&) = default;
        SharedComponentEntry& operator=(SharedComponentEntry&&) = default;
    };

    class SharedComponentManager {
    public:
        // Метод для добавления SharedComponent
        template<typename T, typename... Args>
        size_t addSharedComponent(Args&&... p_args) {
            T component(std::forward<Args>(p_args)...);
            size_t hash = SharedComponentHasher<T>{}(component);

            if (auto it = _sharedComponents_internal.find(hash); it != _sharedComponents_internal.end()) {
                // Если компонент уже существует, просто увеличиваем счетчик
                it->second.p_refCount++;
                return hash;
            } else {
                // Если нет, создаем новый
                auto newEntry = std::make_unique<T>(std::move(component));
                // Используем emplace с piecewise_construct для создания объекта на месте
                _sharedComponents_internal.emplace(
                        std::piecewise_construct,
                        std::forward_as_tuple(hash),
                        std::forward_as_tuple(std::move(newEntry), 1, typeid(T))
                );
                return hash;
            }
        }

        // Метод для получения SharedComponent по хешу
        iSharedComponentData* getSharedComponent(size_t p_hash) {
            if (auto it = _sharedComponents_internal.find(p_hash); it != _sharedComponents_internal.end()) {
                return it->second.p_data.get();
            }
            return nullptr;
        }

        // Метод для удаления SharedComponent по хешу
        void removeSharedComponent(size_t p_hash) {
            if (auto it = _sharedComponents_internal.find(p_hash); it != _sharedComponents_internal.end()) {
                it->second.p_refCount--;
                if (it->second.p_refCount == 0) {
                    _sharedComponents_internal.erase(it);
                }
            }
        }

        // Новый метод для получения типа компонента по хешу
        std::type_index getComponentType(size_t p_hash) {
            if (auto it = _sharedComponents_internal.find(p_hash); it != _sharedComponents_internal.end()) {
                return it->second.p_typeIndex;
            }
            return typeid(void); // Возвращаем пустой тип, если не найден
        }

        // Публичный доступ к мапе для тестов
        std::unordered_map<size_t, SharedComponentEntry>& _sharedComponents = _sharedComponents_internal;

    private:
        std::unordered_map<size_t, SharedComponentEntry> _sharedComponents_internal;
    };
}