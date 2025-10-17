#pragma once

#include <cstring>
#include <iostream>
#include <string>
#include <vector>
#include <sstream> // Для удобного форматирования строки

#include "Colors.hpp"

namespace Debug {
    /**
     * @struct CallStackFrame
     * @brief Структура, представляющая один фрейм в стеке вызовов.
     * @details Содержит имя файла, номер строки и имя функции.
     */
    struct CallStackFrame {
        std::string file;
        int line;
        std::string function;
    };

    /**
     * @class CallStack
     * @brief Класс для сбора и хранения стека вызовов.
     * * Использует структуру CallStackFrame.
     * * Не является потокобезопасным самостоятельно, управляется CallStackManager.
     */
    class CallStack {
    private:
        std::vector<CallStackFrame> _entries;

        // Вспомогательная функция для получения короткого пути к файлу.
        const char *_getShortFilePath(const char *fullPath) const {
            const char *srcTag = "src/";
            const char *includeTag = "include/";

            const char *first_src_ptr = strstr(fullPath, srcTag);
            if (first_src_ptr) {
                return first_src_ptr + strlen(srcTag);
            }

            const char *first_include_ptr = strstr(fullPath, includeTag);
            if (first_include_ptr) {
                return first_include_ptr + strlen(includeTag);
            }

            return fullPath;
        }


        std::tuple<int, int, int> _parseRgbFromAnsi(const std::string &ansiColor) const {
            size_t start = ansiColor.find("38;2;") + 5;
            size_t end = ansiColor.find("m", start);
            std::string rgb = ansiColor.substr(start, end - start);

            std::stringstream ss(rgb);
            std::string r_str, g_str, b_str;
            std::getline(ss, r_str, ';');
            std::getline(ss, g_str, ';');
            std::getline(ss, b_str, ';');

            return {std::stoi(r_str), std::stoi(g_str), std::stoi(b_str)};
        }

        // Вспомогательная функция для получения цвета с затуханием
        std::string _getFadedColor(int index, int totalSize, const std::string &baseColor) const {
            auto [r_base, g_base, b_base] = _parseRgbFromAnsi(baseColor);

            // Конечный цвет (тёмно-серый)
            int r_end = 120, g_end = 120, b_end = 120;

            // Коэффициент затухания, чем ближе к началу стека, тем он насыщеннее
            double fadeFactor = (double) (totalSize - 1 - index) / (totalSize - 1);

            // Интерполяция RGB
            int r = r_end + (int) ((r_base - r_end) * fadeFactor);
            int g = g_end + (int) ((g_base - g_end) * fadeFactor);
            int b = b_end + (int) ((b_base - b_end) * fadeFactor);

            return "\033[38;2;" + std::to_string(r) + ";" + std::to_string(g) + ";" + std::to_string(b) + "m";
        }

        // Вспомогательная функция для получения цвета в градиенте
        std::string _getGradientColor(int index, int totalSize, const std::string &startColor,
                                      const std::string &endColor, double startColorInfluence,
                                      double endColorInfluence) const {
            if (totalSize == 1) {
                totalSize = 4;
                index = 2;
            }
            auto [r_start, g_start, b_start] = _parseRgbFromAnsi(startColor);
            auto [r_end, g_end, b_end] = _parseRgbFromAnsi(endColor);

            // Коэффициент линейной интерполяции (progress) от 0.0 до 1.0
            double progress = (double) index / (totalSize - 1);

            // Вычисляем финальный коэффициент, который интерполирует между startColorInfluence и endColorInfluence
            double lerpFactor = startColorInfluence * (1.0 - progress) + endColorInfluence * progress;

            // Интерполяция RGB
            int r = (int) (r_start * (1.0 - lerpFactor) + r_end * lerpFactor);
            int g = (int) (g_start * (1.0 - lerpFactor) + g_end * lerpFactor);
            int b = (int) (b_start * (1.0 - lerpFactor) + b_end * lerpFactor);

            return "\033[38;2;" + std::to_string(r) + ";" + std::to_string(g) + ";" + std::to_string(b) + "m";
        }

    public:
        [[nodiscard]] int getSize() const {
            return static_cast<int>(_entries.size());
        }

        const CallStackFrame *getLast() const {
            // Добавлено const
            if (_entries.empty()) {
                // Обработка случая пустого стека, чтобы избежать падения
                // Или бросать исключение, если это ожидаемое поведение (с включенными исключениями)
                // throw std::out_of_range("CallStack: getLast() called on empty stack");
                return nullptr; // Возвращаем пустую пару
            }
            // Use .back() for idiomatic access to the last element.
            return &_entries.back();
        }

        static std::string ExtractFileNameAndLine(const std::string &fullPath);

        // Добавляет новый фрейм в стек.
        CallStack &Add(const char *file, int line, const char *function) {
            _entries.emplace_back(CallStackFrame{file, line, function});
            return *this;
        }

        // Удаляет последний фрейм из стека.
        void Pop() {
            if (!_entries.empty()) {
                _entries.pop_back();
            }
        }

        // Очищает весь стек.
        void Clear() {
            _entries.clear();
        }

        std::string _getIDEFileLineLinkPath(const std::string &p_scriptFullPath) const {
            std::ostringstream oss;
            // File "/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/Wudgine/modules/Wudgine/Builder/scripts/embed_cmake.py", line 1
            // oss << "File \"" << p_scriptFullPath << "\", line " << p_scriptLine;
            oss << _getShortFilePath(p_scriptFullPath.c_str());
            std::string result = oss.str();
            return result;
        }

        // Возвращает строковое представление стека.
        std::string ToString(const std::string &fromColor, const std::string &toColor) const {
            std::stringstream ss;
            if (_entries.empty()) {
                ss << "(Empty)";
                return ss.str();
            }

            const int len = static_cast<int>(_entries.size());
            std::vector<std::string> leftParts;
            std::vector<std::string> rightParts;
            size_t maxLeftLen = 0;

            for (int i = 0; i < len; ++i) {
                const auto &entry = _entries[i];
                std::string padding(len - i - 1, ' ');

                std::string left = "" + _getIDEFileLineLinkPath((entry.file).c_str()) + "" + padding;
                std::string right = " line " + std::to_string(entry.line) + ": (#" + std::to_string(i + 1) + ") in " +
                                    entry.function;

                leftParts.push_back(left);
                rightParts.push_back(right);

                maxLeftLen = std::max(maxLeftLen, left.length());
            }

            // Формируем финальный вывод
            for (int i = 0; i < len; ++i) {
                std::string color = _getGradientColor(i, len, toColor, fromColor, 0, 0.7);
                std::string left = leftParts[i];
                std::string right = rightParts[i];

                std::string padding(maxLeftLen - left.length(), ' ');

                ss << color << Colors::ITALIC
                        << padding << left << right << Colors::RESET;

                if (i < len - 1) ss << "\n";
            }

            return ss.str();
        }
    };

    /**
     * @class CallStackManager
     * @brief Класс-менеджер для управления потоко-локальным CallStack.
     * * Инкапсулирует логику хранения и доступа к стеку для каждого потока.
     */
    class CallStackManager {
    public:
        // Возвращает ссылку на потоко-локальный CallStack.
        static CallStack &getStack() {
            // thread_local гарантирует, что у каждого потока будет свой уникальный CallStack.
            thread_local CallStack stack;
            return stack;
        }

        static void Pop() {
            getStack().Pop();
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
                getStack().Add(file, line, function);
            }

            // Деструктор: удаляет фрейм из стека при выходе из области видимости.
            ~Guard() {
                getStack().Pop();
            }
        };
    };
}
