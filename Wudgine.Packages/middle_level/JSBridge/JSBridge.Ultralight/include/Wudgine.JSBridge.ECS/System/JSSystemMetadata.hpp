#pragma once

#include <vector>

#include "JSSystemConfigData.hpp"

// C++: Общая структура для хранения метаданных о регистрации системы
class JSSystemMetadata {
public:
    JSSystemConfigParser config;

    std::string name;

    double requiredInterval = 0.0; // Требуемый интервал между вызовами (в секундах). 0.0 = каждый кадр.
    double lastUpdateTime = 0.0; // Время последнего успешного вызова (накопительное время).

    // ... дополнительные данные, например, имя системы ...
};

