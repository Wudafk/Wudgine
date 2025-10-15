#pragma once

#include <string>

namespace Debug {
    class CallStack {
    public:
        std::string ToString(const std::string &fromColor, const std::string &toColor) const {
            return std::string();
        }

        // Добавляет новый фрейм в стек.
        CallStack &Add(const char *file, int line, const char *function) {
            return *this;
        }

        [[nodiscard]] int getSize() const {
            return 0;
        }
    };

    class CallStackManager {
    public:
        // Возвращает ссылку на потоко-локальный CallStack.
        static CallStack &getStack() {
            // thread_local гарантирует, что у каждого потока будет свой уникальный CallStack.
            thread_local CallStack stack; // Объект CallStack создаётся один раз для каждого потока
            return stack;
        }

        static void Pop() {
        }

        /**
         * @class Guard
         * @brief Класс-страж, который использует RAII для автоматического управления стеком.
         * * Конструктор добавляет фрейм, деструктор удаляет его.
         */
        class Guard {
        public:
            // Конструктор: добавляет фрейм в стек.
            Guard(const char *file, int line, const char *function) {
            }

            // Деструктор: удаляет фрейм из стека при выходе из области видимости.
            ~Guard() {
            }
        };
    };
}
