#pragma once

#include <iomanip>
#include <vector>

// C++: Структура для хранения распарсенных данных из JSON/JS
struct JSSystemConfigData {
    // Для Filter (мы не можем использовать type_index без typeid, используем строки)
    std::vector<std::string> FilterWith;
    std::vector<std::string> FilterExclude;
    std::vector<std::string> FilterAny;
    std::vector<std::string> FilterTag;
    // ... FilterExclude, FilterAny, FilterTag (для других целей)

    // Для Sorting (используем строки для имен систем/групп)
    std::string UpdateInGroup;
    std::vector<std::string> UpdateAfter;
    std::vector<std::string> UpdateBefore;

    // Для Fps
    double Fps = 0.0;

    /**
     * @brief Преобразует конфигурацию в форматированную строку для логирования.
     * @return std::string - Форматированное представление конфигурации.
     */
    std::string ToString() const {
        std::stringstream ss;
        ss << "{\n";

        // --- Filter ---
        ss << "  Filter:\n";
        ss << "    With: "    << joinVector(FilterWith)    << "\n";
        ss << "    Exclude: " << joinVector(FilterExclude) << "\n";
        ss << "    Any: "     << joinVector(FilterAny)     << "\n";
        ss << "    Tag: "     << joinVector(FilterTag)     << "\n";

        // --- Sorting ---
        ss << "  Sorting:\n";
        ss << "    UpdateInGroup: \"" << (UpdateInGroup.empty() ? "(none)" : UpdateInGroup) << "\"\n";
        ss << "    UpdateAfter: "  << joinVector(UpdateAfter)  << "\n";
        ss << "    UpdateBefore: " << joinVector(UpdateBefore) << "\n";

        // --- Fps ---
        ss << "  Fps: " << std::fixed << std::setprecision(2) << Fps << "\n";
        ss << "}";

        return ss.str();
    }

private:
    /**
     * @brief Вспомогательная функция для объединения элементов вектора в строку.
     * @param vec Вектор строк.
     * @return std::string - Строка вида [ "elem1", "elem2" ].
     */
    std::string joinVector(const std::vector<std::string>& vec) const {
        if (vec.empty()) {
            return "[]";
        }
        std::string result = "[ ";
        for (size_t i = 0; i < vec.size(); ++i) {
            result += "\"" + vec[i] + "\"";
            if (i < vec.size() - 1) {
                result += ", ";
            }
        }
        result += " ]";
        return result;
    }
};


