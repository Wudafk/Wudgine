#pragma once

#include <functional>
#include <type_traits>

namespace ECS {

    // Базовый интерфейс для всех SharedComponent
    class iSharedComponentData {
    public:
        virtual ~iSharedComponentData() = default;
        virtual size_t getHash() const = 0;
        virtual bool operator==(const iSharedComponentData& other) const = 0;
    };

    // Шаблонный класс-хешер для ISharedComponentData
    template<typename T>
    struct SharedComponentHasher {
        size_t operator()(const T& obj) const {
            if constexpr (std::is_base_of<iSharedComponentData, T>::value) {
                return obj.getHash();
            } else {
                return std::hash<T>{}(obj);
            }
        }
    };
}