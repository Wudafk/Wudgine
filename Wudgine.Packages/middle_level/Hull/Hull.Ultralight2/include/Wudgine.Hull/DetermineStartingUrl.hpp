#pragma once

#include <iostream>
#include <string>
#include <filesystem>

#ifdef _WIN32
    // Windows: WinAPI
    #include <windows.h>
    std::string GetExecutablePath() {
        char path[MAX_PATH];
        if (GetModuleFileNameA(NULL, path, MAX_PATH) > 0) {
            return path;
        }
        return "";
    }
#elif __linux__
// Linux: proc filesystem
#include <unistd.h>
#include <limits.h> // Для PATH_MAX
std::string GetExecutablePath() {
        char path[PATH_MAX];
        // /proc/self/exe — это символическая ссылка на путь к запущенной программе
        ssize_t len = readlink("/proc/self/exe", path, sizeof(path) - 1);
        if (len != -1) {
            path[len] = '\0'; // Добавляем завершающий ноль
            return path;
        }
        return "";
    }
#elif __APPLE__
// macOS: Mach-O/dyld
#include <mach-o/dyld.h>
std::string GetExecutablePath() {
        char path[1024];
        uint32_t size = sizeof(path);
        if (_NSGetExecutablePath(path, &size) == 0) {
            return std::string(path);
        }
        return "";
    }
#else
// Другие ОС: возвращаем пустую строку
std::string GetExecutablePath() {
        return "";
    }
#endif

///

namespace fs = std::filesystem;

std::string DetermineStartingURL() {
    std::string executablePath = GetExecutablePath();

    if (executablePath.empty()) {
        std::cerr << "Cannot determine executable path. Defaulting to remote URL.\n";
        return "http://localhost:3000"; // Запасной вариант
    }fs::path exePath = fs::path(executablePath);
    fs::path resourcePath;
    bool isBundleMode = false;

#ifdef __APPLE__
    // --- Логика, специфичная для macOS Bundle ---
    const std::string bundleMarker = ".app/Contents/MacOS/";

    // 1. Проверяем, запущен ли файл из стандартного места внутри Bundle
    if (executablePath.find(bundleMarker) != std::string::npos) {
        isBundleMode = true;

        // 2. Находим корень Bundle (.app)
        // Обрезаем путь до ".app/Contents/MacOS/"
        size_t pos = executablePath.find(bundleMarker);
        // pos указывает на начало ".app/Contents/MacOS/"

        // 3. Строим путь к ресурсам относительно корня Bundle
        // Предполагаем, что имя .app/ находится прямо перед ".app/Contents/MacOS/"
        // Для надежности найдем начало имени приложения (до первого слэша)

        // Переходим на 3 уровня вверх от исполняемого файла, чтобы попасть в корень .app
        // /.../App.app/Contents/MacOS/Executable -> /.../App.app/
        fs::path bundleRoot = exePath.parent_path().parent_path().parent_path();

        // 4. Собираем полный путь к index.html внутри Bundle
        resourcePath = bundleRoot / "Contents" / "resources" / "frontend" / "public" / "index.html";

        // ВАЖНО: На macOS, если вы запускаете "сырой" файл,
        // он не содержит ".app/Contents/MacOS/" и попадет в секцию else.
    }
#endif

    if (!isBundleMode) {
        // --- Логика для Windows, Linux и "сырого" запуска на macOS ---

        // В этих ОС ищем index.html рядом с исполняемым файлом.
        fs::path exeDir = exePath.parent_path();
        resourcePath = exeDir / "index.html";
    }


    if (fs::exists(resourcePath)) {
        // --- РЕЖИМ 1: Ресурс найден ---

        // Конвертируем путь в строку и добавляем префикс file://
        return "file://" + resourcePath.string();
    } else {
        // --- РЕЖИМ 2: Ресурс не найден ---

        return "http://localhost:3000";
    }
}