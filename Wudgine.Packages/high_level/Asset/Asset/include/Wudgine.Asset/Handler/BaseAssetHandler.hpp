#pragma once

#define JSON_NOEXCEPTION
#include "nlohmann/json.hpp"
#include "Debug/Debug.hpp"
#include <fstream>

namespace Wudgine::Asset {

    class BaseAssetHandler {
    protected:
        nlohmann::json LoadJsonFromFile(const std::string &filePath) {
            std::ifstream file(filePath);
            if (!file.is_open()) {
                DEBUG::Throw("Failed to open file: " + filePath);
            }
            nlohmann::json jsonData;
            file >> jsonData;
            return jsonData;
        }
        // You could add other common methods here like file path sanitization.
    };

}