// Core/Types/ID.h (библиотека Core)
#pragma once

#include <cstdint>
#include <type_traits>
#include <ostream>

template <typename Tag, typename T = uint32_t>
class TypedId {
public:
    TypedId() : m_value(0) {}
    explicit TypedId(T value) : m_value(value) {}

    T GetValue() const { return m_value; }

    bool operator==(const TypedId& other) const { return m_value == other.m_value; }
    bool operator!=(const TypedId& other) const { return !(*this == other); }
    bool operator<(const TypedId& other) const { return m_value < other.m_value; }


    // ДОБАВЬТЕ ЭТОТ ОПЕРАТОР ПРЕОБРАЗОВАНИЯ
    explicit operator uint32_t() const {
        return m_value;
    }

private:
    T m_value;
};

namespace std {
    template <typename Tag, typename T>
    struct hash<TypedId<Tag, T>> {
    std::size_t operator()(const TypedId<Tag, T>& id) const noexcept {
        // Используем стандартный хеш для базового типа
        return std::hash<T>{}(id.GetValue());
    }
};
}


template <typename Tag, typename T>
std::ostream& operator<<(std::ostream& os, const TypedId<Tag, T>& id) {
    os << id.GetValue();
    return os;
}