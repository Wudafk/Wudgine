#include "Debug/Debug.hpp"

using namespace Debug;

namespace Debug_Tests {
    class DebuggingTest {
    public:
        void runAllTests() {
            _w();
            _w(_testBasicLogging());
            _w(_testMessageCustomization());
            _w(_testAssertAndThrow());
            _w(_testCallStackTracing());
            _w(_testCombinedFormatting());

            std::cout << "All tests completed successfully." << std::endl;
        }

    private:
        // Проверка базовых типов сообщений (Log, Warning, Error)
        void _testBasicLogging() {
            _w();
            DEBUG::Message("This is a standard message.") << "qwe";
            DEBUG::Log("This is a standard log message.") << "qwe";
            DEBUG::Warning("This is a warning message.") << "";
            DEBUG::Error("This is an error message.");
        }

        // Проверка кастомизации сообщений
        void _testMessageCustomization() {
            _w();
            DEBUG::Message(
                LogStream::Message("Custom message with sub title and other color.")
                .SetTitle("[SUB_TITLE]")
                .SetColor(Colors::TEXT_COLOR_CYAN_SOFT)
                .ToString()
            );

            DEBUG::Message(
                LogStream::Message("Message without a title.")
                .NoTitle()
                .ToString()
            ).NoTitle();
        }

        // Проверка макросов Assert и Throw
        void _testAssertAndThrow() {
            _w();
            DEBUG::Assert(true, "This assert should pass.");
        }

        // Проверка корректности вывода стека вызовов
        void _testCallStackTracing() {
            _w();
            _innerFunction();
        }

        void _innerFunction() {
            _w();
            DEBUG::Log("Call stack tracing test: inside inner function.");
        }

        // Тест комбинирования аргументов и потокового ввода
        void _testCombinedFormatting() {
            _w();
            int p_score = 100;
            std::string p_player = "Player_One";
            float p_speed = 15.5f;

            // 1. Использование только аргументов
            DEBUG::Log("Player: ", p_player, ", Score: ", p_score, ", Speed: ", p_speed);

            // 2. Использование только потока
            DEBUG::Log("Game_State: ") << "Running" << ", Level: " << 5 << ", Time: " << 120.5f;

            // 3. Комбинация аргументов и потока
            DEBUG::Log("Combined Log. Level: ", 5) << " and " << "Score: " << 200;
        }
    };
}
