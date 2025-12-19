#pragma once
#include <string>

#include "SystemConfigParser.hpp"

namespace ECS {
    namespace internal {
        template<typename... T>
        struct TypeList {
        };
    }

    class iBaseSystem {
    public:
        virtual ~iBaseSystem() = default;

        // Флаг включения
        bool isEnabled() const { return _enabled; }
        void setEnabled(bool state) { _enabled = state; }

        virtual std::string getName() {
            // typeid(this).name() возвращает "манглированное" имя (зависит от компилятора)
            // Для GCC/Clang имя будет странным, для MSVC — понятным.
            return typeid(*this).name();
            // return "Unknown";
        }
    private:
        bool _enabled = true; // По умолчанию система включена
    };

    template<typename... TArgs>
    class iSystem : public SystemConfigParser<TArgs...>, public iBaseSystem {

    };
}