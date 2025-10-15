#pragma once // Гарантирует, что файл включается только один раз

#include "ECS/Component/ComponentMetadata.hpp"

namespace ECS {
    template <size_t N>
struct fixed_string {
        char data[N]{};

        constexpr fixed_string(const char (&str)[N]) {
            std::copy_n(str, N, data);
        }

        constexpr operator std::string_view() const {
            return std::string_view(data, N - 1);
        }

        // New method for converting to std::string
        std::string to_string() const {
            return std::string(data, N - 1);
        }
    };

    template <size_t N>
consteval fixed_string<N> makeId(const char (&str)[N]) {
        return fixed_string<N>(str);
    }


    // consteval auto makeId(const char *str) {
    //     return str; // maybe wrap in fixed_string
    // }
#define ID(ns, name) makeId(#ns "::" #name)

    /**
     * @brief
     */
    template<typename TComponent, auto TName>
    class iComponent {
    public:
        // Виртуальный деструктор абсолютно необходим для полиморфных базовых классов.
        // Это гарантирует правильное освобождение памяти при удалении объектов производных классов
        // через указатель или ссылку на базовый класс.
        // virtual ~iComponent() = default; // виртуальный деструктор создает смещение 8 бит, что мешает автоматическому определению размера. Если в будущем действительно понадобится виртуальный конструктор, то можно в определение смещения отнимать значение 8.
        // static constexpr auto id = TName;

        class iComponentId {
        public:
            static constexpr auto id = TName;
        };
    };



    // class QWE : public iComponent<QWE, ID("QWE")> {
    //
    // };
    //
    // void QWEw() {
    //     auto qweId = QWE::iComponentId::id;
    // }

}