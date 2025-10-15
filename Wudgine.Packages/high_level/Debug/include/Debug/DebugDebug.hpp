#pragma once

#define W_DEBUG_BUILD 1

#if W_DEBUG_BUILD

#include <utility> // Для std::move
#include <sstream> // Для std::stringstream

#include "Colors.hpp"
#include "CallStack.hpp"
#include <iostream>
#include <string>
#include "MessageStreamType.hpp"
#include "Icons.hpp"

#include <magic_enum/magic_enum.hpp>

#if defined(GODOT_BUILD) && GODOT_BUILD == 1
#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/core/error_macros.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include "godot_cpp/variant/array.hpp"
#include "godot_cpp/variant/variant.hpp"
#include "godot_cpp/variant/char_string.hpp"
#endif

namespace Debug {

    class Endl final {
    };

    static Endl End;


    class MessageStream; // Предварительное объявление
//    class Endl; // Предварительное объявление

    inline std::string _message(const std::string &title, const std::string &message, const std::string &messageColor) {
        auto isReverseColorBackground = false;
        auto reverseColorBackground = isReverseColorBackground ? Colors::REVERSE_COLOR_BACKGROUND : "";
#if defined(GODOT_BUILD) && GODOT_BUILD == 1
        std::ostringstream oss;
        (oss << Colors::BOLD_GODOT_BEGIN << Colors::ITALIC_GODOT_BEGIN << Colors::GodotColorBegin(messageColor) << reverseColorBackground << title <<
        message << Colors::GodotColorEnd() << Colors::ITALIC_GODOT_END << Colors::BOLD_GODOT_END); // fold expression

        return oss.str();
#else
        std::ostringstream oss;
        (oss << Colors::RESET << Colors::BOLD << Colors::ITALIC << messageColor << reverseColorBackground << title <<
         message << Colors::RESET);
        return oss.str();
#endif
    }

    inline void _drawMessage(const std::string &message, const std::string &messageColor, CallStack &callStack,
                             std::ostream &out, const bool &p_flush = false) {
#if defined(GODOT_BUILD) && GODOT_BUILD == 1
        godot::UtilityFunctions::print_rich(godot::String(message.c_str()));
        if (p_flush) {
            std::cout << std::flush;
        } else {
        }

#else
        if (p_flush) {
            out << message << std::flush;
        } else {
            out << message << std::endl;
        }
#endif
    }

    inline void _drawCallStack(const std::string &message, const std::string &messageColor, CallStack &callStack,
                               std::ostream &out, const bool &p_flush = false) {
        if (callStack.getSize() > 0) {
#if defined(GODOT_BUILD) && GODOT_BUILD == 1
            // godot::UtilityFunctions::print_rich(godot::String("[color=") + godot::String(Colors::MESSAGE_COLOR_CALLSTACK.c_str()) + "]CallStack:\n",
            //                                     godot::String(callStack.ToString(messageColor, Colors::MESSAGE_COLOR_CALLSTACK).c_str()), godot::String("[/color]"));
#else
            out << callStack.ToString(messageColor, Colors::MESSAGE_COLOR_CALLSTACK) << Colors::RESET << std::endl;
#endif
        }
    }


    class MessageStream final {
    protected:

    private:
        std::stringstream _stream;
        Debug::MessageStreamType _messageStreamType;
        CallStack &_callStack;
        bool _condition = false;
        bool _isFinished = false;
        const std::string _arguments;
        bool _noTitle = false;
        bool _flush = false;
        std::string _title;
        std::string _color;

        static MessageStream _create_(MessageStreamType p_messageStreamType, std::string p_messageColor,
                                  const std::string &p_arguments = "",
                                  const bool p_condition = false) {
            return MessageStream{
                p_messageStreamType, p_messageColor, CallStackManager::getStack(), p_condition, p_arguments
            };
        }

        template<typename... Args>
        static MessageStream _create(MessageStreamType p_messageStreamType, std::string p_messageColor, const bool p_condition,
                                 Args &&... args) {
            std::ostringstream oss;
            (oss << ... << std::forward<Args>(args)); // fold expression
            return _create_(p_messageStreamType, p_messageColor, oss.str(), p_condition);
        }

        template<typename... Args>
        static MessageStream _create(MessageStreamType p_messageStreamType, std::string p_messageColor, Args &&... args) {
            std::ostringstream oss;
            (oss << ... << std::forward<Args>(args)); // fold expression

            return _create_(p_messageStreamType, p_messageColor, oss.str());
        }

    public:
        // static MessageStream create(MessageStreamType p_MessageStreamType, CallStack &cs, bool p_condition = false) {
        //     return MessageStream(p_MessageStreamType, cs, p_condition);
        // }

        MessageStream(MessageStreamType p_messageStreamType, const std::string &p_color, CallStack &cs, bool p_condition = false,
                  const std::string &p_arguments = "") : _messageStreamType(
                p_messageStreamType), _callStack(cs), _condition(p_condition),
                                                         _isFinished(false),
                                                         _arguments(p_arguments),
                                                         _color(p_color) {
        }

        MessageStream &SetFlush(const bool &p_flush) {
            _flush = p_flush;
            return *this;
        }

        MessageStream &SetColor(const std::string &color) {
            _color = color;
            return *this;
        }

        MessageStream &SetTitle(const std::string &p_title) {
            _title = p_title;
            return *this;
        }

        MessageStream &NoTitle() {
            _noTitle = true;
            return *this;
        }

        std::string ToString() {
            std::string title;
            if (_noTitle) {
                title = "";
            } else {
                if (!_title.empty()) {
                    title = _title + ": ";
                } else {
                    constexpr auto messageStreamTypeNames = magic_enum::enum_names<MessageStreamType>();
                    const std::string messageStreamTypeStr = std::string(messageStreamTypeNames[_messageStreamType]);
                    title = "[" + messageStreamTypeStr + "]: ";
                }
            }

            const auto message = _arguments + _stream.str();
            const auto result = _message(title, message, _color);
            _isFinished = true;
            return result;
        }

        // MessageStream &AttachMetadata(const std::string &key, const std::string &value) {
        //     _metadata[key] = value;
        //     return *this;
        // }

        ~MessageStream() {
            // Если поток не был завершен явно через Debug::End или std::endl,
            // завершаем его при уничтожении объекта, чтобы избежать потери данных.

            if (!_isFinished) {
                _isFinished = true;

                _printOutput();
            }
        }

        MessageStream(std::string msg) : _messageStreamType(
                MessageStreamType::Info), _callStack(CallStackManager::getStack()), _condition(false),
                          _isFinished(false),
                          _arguments(msg),
                          _color(Colors::MESSAGE_COLOR_LOG) {
        }

//        template<typename... Args>
//        static MessageStream LogStream(Args &&... args) {
//            return _create(MessageStreamType::Log, Debug::Colors::MESSAGE_COLOR_LOG, args...);
//        }
//        template<typename... Args>
//        static MessageStream WarningStream(Args &&... args) {
//            return _create(MessageStreamType::Warning, Debug::Colors::MESSAGE_COLOR_WARNING, args...);
//        }
//        template<typename... Args>
//        static MessageStream ErrorStream(Args &&... args) {
//            return _create(MessageStreamType::Error, Debug::Colors::MESSAGE_COLOR_ERROR, args...);
//        }
//        template<typename... Args>
//        static MessageStream FatalErrorStream(Args &&... args) {
//            return _create(MessageStreamType::Error, Debug::Colors::MESSAGE_COLOR_ERROR, args...);
//        }
//        template<typename... Args>
//        static MessageStream ThrowStream(Args &&... args) {
//            return _create(MessageStreamType::Throw, Debug::Colors::MESSAGE_COLOR_THROW, args...);
//        }


        template<typename... Args>
        static void Info(Args &&... args) {
            _create(MessageStreamType::Info, Debug::Colors::MESSAGE_COLOR_CALLSTACK, args...) << Debug::End;
        }
        template<typename... Args>
        static void Log(Args &&... args) {
            _create(MessageStreamType::Log, Debug::Colors::MESSAGE_COLOR_LOG, args...) << Debug::End;
        }
        template<typename... Args>
        static void Warning(Args &&... args) {
            _create(MessageStreamType::Warning, Debug::Colors::MESSAGE_COLOR_WARNING, args...) << Debug::End;
        }
        template<typename... Args>
        static void Error(Args &&... args) {
            _create(MessageStreamType::Error, Debug::Colors::MESSAGE_COLOR_ERROR, args...) << Debug::End;
        }

        template<typename... Args>
        static void FatalError(Args &&... args) {
            _create(MessageStreamType::FatalError, Debug::Colors::MESSAGE_COLOR_FATAL_ERROR, args...) << Debug::End;
            abort();
        }

        template<typename... Args>
        static void Throw(Args &&... args) {
            _create(MessageStreamType::Throw, Debug::Colors::MESSAGE_COLOR_THROW, args...) << Debug::End;
            abort();
        }

        template<typename... Args>
        static void Assert(bool condition, Args &&... args) {
            MessageStream stream = _create(MessageStreamType::Assert, Debug::Colors::MESSAGE_COLOR_ASSERT, condition, args...);
            stream << Debug::End;
            if (!condition) {
                abort();
            }
        }

        void _printOutput() {
            std::ostream *out;
            switch (_messageStreamType) {
                case MessageStreamType::FatalError:
                case MessageStreamType::Error:
                case MessageStreamType::Throw:
                    out = &std::cerr;
                    break;
                case MessageStreamType::Assert:
                    out = &std::cerr;
                    if (_condition) {
                        return;
                    }
                    break;
                default:
                    out = &std::cout;
                    break;
            }

            const auto mess = ToString();

            if (_messageStreamType != MessageStreamType::Info && _messageStreamType != MessageStreamType::FatalError) {
                _drawCallStack(mess, _color, _callStack, *out, _flush);
            }
            _drawMessage(" " + convertMessageStreamTypeToTextIcon(_messageStreamType) + " " + mess, _color, _callStack,
                         *out, _flush);
        }

        template<typename T>
        MessageStream &operator<<(const T &data) {
            _stream << data;
            return *this;
        }

        using OstreamManipulator = std::ostream& (*)(std::ostream &);

        MessageStream &operator<<(OstreamManipulator manip) {
            // Применяем манипулятор к внутреннему потоку.
            manip(_stream);
            // Если это std::endl, то завершаем лог
            if (manip == static_cast<OstreamManipulator>(std::endl)) {
                if (!_isFinished) {
                    _printOutput();
                    _isFinished = true;
                };
                // CallStackManager::Pop();
            }
            return *this;
        }

        // Перегрузка для завершающего объекта Debug::End.
        // Вызывает соответствующую функцию-реализацию лога.
        MessageStream &operator<<(const Endl &end) {
            if (_isFinished) return *this;
            _printOutput();
            _isFinished = true;
            CallStackManager::Pop();
            return *this;
        }
    };
}

#endif
