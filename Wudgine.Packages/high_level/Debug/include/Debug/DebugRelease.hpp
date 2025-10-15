#pragma once

#if W_DEBUG_BUILD
#else

#include <string>
#include <iostream>

namespace Debug {
    class Endl final {
    };

    static Endl End;


    struct MessageStream {
        // Операторы для приема любых типов данных
        template<typename T>
        constexpr MessageStream &operator<<(T &&) noexcept {
            return *this;
        }

        using OstreamManipulator = std::ostream& (*)(std::ostream &);

        MessageStream &operator<<(OstreamManipulator manip) {
            return *this;
        }

        // Методы, которые возвращают себя для цепочки вызовов
        constexpr MessageStream &SetColor(const std::string &color) noexcept { return *this; }
        constexpr MessageStream &SetFlush(const bool &p_flush) noexcept { return *this; }
        constexpr MessageStream &SetTitle(const std::string &p_title) noexcept { return *this; }
        constexpr MessageStream &NoTitle() noexcept { return *this; }

        std::string ToString() const noexcept { return ""; }

        template<typename... Args>
        static constexpr void Info(Args &&... args) noexcept {
            ((std::cout << std::forward<Args>(args)), ...) << std::endl;
        }

        template<typename... Args>
        static constexpr void Log(Args &&...) noexcept {}

        template<typename... Args>
        static constexpr void Warning(Args &&...) noexcept {}

        template<typename... Args>
        static constexpr void Error(Args &&...) noexcept {}

        template<typename... Args, typename TReturn>
        static constexpr void FatalError(Args &&... args) noexcept {
            ((std::cerr << "[FATAL_ERROR]" <<std::forward<Args>(args)), ...) << std::endl;
        }

        template<typename... Args>
        static constexpr void Throw(Args &&...) noexcept {}

        template<typename... Args>
        static constexpr void Assert(bool, Args &&...) noexcept {}



//        template<typename... Args>
//        static constexpr LogStream Message(Args &&...) noexcept { return {}; }
//
//        template<typename... Args>
//        static constexpr LogStream Log(Args &&...) noexcept { return {}; }
//
//        template<typename... Args>
//        static constexpr LogStream Warning(Args &&...) noexcept { return {}; }
//
//        template<typename... Args>
//        static constexpr LogStream Error(Args &&...) noexcept { return {}; }
//
//        template<typename... Args>
//        static constexpr LogStream Throw(Args &&...) noexcept { return {}; }
//
//        template<typename... Args>
//        static constexpr void Assert(bool, Args &&...) noexcept { return; }
    };
}

#endif
