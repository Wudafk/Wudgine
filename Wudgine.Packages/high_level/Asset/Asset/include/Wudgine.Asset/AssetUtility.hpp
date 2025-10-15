#pragma once

#include <iostream>
#include "Debug/Debug.hpp"

class AssetUtility {
public:
// Функция для чтения бинарного файла, перенесенная из AssetLoader
    static const std::vector<char> ReadFile(const std::string &filename) {
        std::ifstream file(filename, std::ios::ate | std::ios::binary);
        if (!file.is_open()) {
            DEBUG_FATAL_ERROR("Failed to open file: " + filename, std::vector<char>());
        }

        size_t fileSize = (size_t) file.tellg();
        std::vector<char> buffer(fileSize);
        file.seekg(0);
        file.read(buffer.data(), fileSize);
        file.close();

        return buffer;
    }

    static std::string getFileExtension(const std::string &path) {
        size_t dotPos = path.find_last_of('.');
        if (dotPos == std::string::npos) {
            return "";
        }
        return path.substr(dotPos + 1);
    }

    static std::string GetDirectoryPath(const std::string& filePath) {
        // Находим последнюю позицию разделителя директорий
        size_t lastSlashPos = filePath.find_last_of("/\\");

        // Если разделитель не найден, значит это файл в текущей директории
        if (lastSlashPos == std::string::npos) {
            return "";
        }

        // Возвращаем подстроку от начала до последней косой черты
        return filePath.substr(0, lastSlashPos);
    }

};