#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <optional>   // Для std::optional
#include <algorithm>  // Для std::find

/**
 * @brief Проверяет, существует ли опция (флаг) в аргументах командной строки.
 * @param args Вектор аргументов.
 * @param option Имя опции для поиска (например, "-h" или "--help").
 * @return true, если опция найдена, иначе false.
 */
bool cmdOptionExists(const std::vector<std::string>& args, const std::string& option) {
    // std::find ищет первое вхождение option в диапазоне [args.begin(), args.end()]
    return std::find(args.begin(), args.end(), option) != args.end();
}

/**
 * @brief Получает значение, следующее за указанной опцией.
 * @param args Вектор аргументов.
 * @param option Имя опции для поиска (например, "-f" или "--file").
 * @return std::optional<std::string>, содержащий значение, если оно найдено.
 * В противном случае возвращает пустой std::optional (std::nullopt).
 */
std::optional<std::string> getCmdOption(const std::vector<std::string>& args, const std::string& option) {
    // Находим итератор на элемент с искомой опцией
    auto it = std::find(args.begin(), args.end(), option);

    // Проверяем, что опция найдена И это не последний элемент в векторе
    if (it != args.end() && ++it != args.end()) {
        // Дополнительная проверка: следующий элемент не должен быть другой опцией
        if ((*it).rfind("-", 0) != 0) {
            return *it; // Возвращаем значение
        }
    }

    return std::nullopt; // Возвращаем "ничего", если значение не найдено
}