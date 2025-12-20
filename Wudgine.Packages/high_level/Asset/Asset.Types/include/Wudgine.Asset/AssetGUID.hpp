#pragma once

#include <atomic>
#include <string>
#include <functional>
#include <cstdint>
#include <iostream>
#include <__ostream/basic_ostream.h>

namespace Wudgine::Asset {

class AssetGUID {
public:
    AssetGUID();                              // Генерация нового GUID
    explicit AssetGUID(const std::string&);   // Из строки
    const std::string& ToString() const;      // Получить строковое представление
    bool IsValid() const;

    bool operator==(const AssetGUID&) const;
    bool operator!=(const AssetGUID&) const;
    bool operator<(const AssetGUID&) const;   // Для сортировки

    static AssetGUID FromPath(const std::string& path); // Хэш пути → GUID

    // Метод для генерации уникального идентификатора в рантайме
    static AssetGUID Generate(const std::string& prefix = "runtime") {
        static std::atomic<uint64_t> s_counter{0};
        // Создаем строку вида "runtime://1", "runtime://2" и т.д.
        // Префикс :// гарантирует, что это не будет похоже на обычный путь к файлу
        std::string virtualPath = prefix + "://" + std::to_string(++s_counter);
        std::cout << "AssetGUID->Generate = " << virtualPath << std::endl;
        return AssetGUID(virtualPath);
    }

    // Понадобится для проверок
    bool isEmpty() const { return value.empty(); }

    // Оператор приведения типа
    operator std::string() const {
        return value; // m_guid - это поле, где хранится строка
    }

private:
    std::string value;
};

// ✅ Перегрузка оператора <<
    inline std::ostream& operator<<(std::ostream& os, const AssetGUID& guid) {
        // Выводим строковое представление GUID
        os << guid.ToString();
        return os;
    }

}


// Add this code outside of the AssetGUID class definition,
// in the global namespace.
namespace std {
    template <>
    struct hash<Wudgine::Asset::AssetGUID> {
        size_t operator()(const Wudgine::Asset::AssetGUID& guid) const {
            // Use std::hash for the underlying string value
            return hash<std::string>()(guid.ToString());
        }
    };
}