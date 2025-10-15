#include <iostream>
#include <csignal>
#include <cstdlib>

#include "CallStack.hpp"

namespace Debug {

    class SignalHandler {
// Функция-обработчик сигнала
        static void signalHandler(int signum) {
            std::cerr << "Произошла фатальная ошибка: \n";
            std::cerr << Debug::CallStackManager::getStack().ToString(Debug::Colors::MESSAGE_COLOR_ERROR, Debug::Colors::TEXT_COLOR_WHITE) << "\n";
            switch (signum) {
                case SIGSEGV:
                    std::cerr << "Ошибка сегментации (Segmentation Fault)!\n";
                    break;
                case SIGFPE:
                    std::cerr << "Ошибка деления на ноль (Floating-Point Exception)!\n";
                    break;
                case SIGABRT:
                    std::cerr << "Прерывание (Abortion)!\n";
                    break;
                case SIGILL:
                    std::cerr << "Недопустимая инструкция (Illegal Instruction)!\n";
                    break;
                case SIGBUS:
                    std::cerr << "Ошибка шины (Bus Error)!\n";
                    break;
                case SIGTERM:
                    std::cerr << "Завершение процесса (Termination)!\n";
                    break;
                default:
                    std::cerr << "Неизвестный сигнал (" << signum << ")!\n";
                    break;
            }
            std::cerr << "Приложение будет закрыто.\n";

            // ✅ Важно: после обработки сигнала, необходимо корректно завершить программу
            // или повторно вызвать сигнал, чтобы обеспечить корректный дамп памяти (core dump)
            // для дальнейшего анализа.
            exit(signum);
        }

    public:
        void Init() {
            // 1. Устанавливаем обработчики для нужных сигналов
            signal(SIGSEGV, signalHandler); // Для ошибок сегментации
            signal(SIGFPE, signalHandler);  // Для деления на ноль
            signal(SIGABRT, signalHandler); // Для abort()
            signal(SIGBUS, signalHandler);  // Для Bus Error

//            // 2. Пример кода, который вызовет ошибку сегментации
//            int *p = nullptr;
//            *p = 42; // Попытка записи по нулевому указателю
        }
    };
}