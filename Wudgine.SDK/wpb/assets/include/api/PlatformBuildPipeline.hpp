#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <memory>
#include <fstream>
#include <cstdlib>

#include "../TemporaryDirectoryGuard.hpp"

namespace fs = std::filesystem;

// 💡 Замените это на реальный путь к вашему кросс-компилятору MinGW-w64
// const std::string MINGW_W64_ROOT_PATH = "/usr/local/opt/mingw-w64";
const std::string MINGW_W64_ROOT_PATH = "/opt/homebrew/opt/mingw-w64";


#if defined(_WIN32)
#include <windows.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#include <vector>
#elif defined(__linux__)
#include <unistd.h>
#include <limits.h>
#endif

namespace {


    // Вспомогательная функция для запуска команды и захвата её вывода (stdout)
    std::string executeCommandAndCaptureOutput(const std::string& cmd) {
        std::array<char, 256> buffer;
        std::string result;
#ifdef _WIN32
        std::unique_ptr<FILE, decltype(&_pclose)> pipe(_popen(cmd.c_str(), "r"), _pclose);
#else
        std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(cmd.c_str(), "r"), pclose);
#endif
        if (!pipe) {
            return ""; // Возвращаем пустую строку в случае ошибки
        }
        while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
            result += buffer.data();
        }
        // Убираем возможные переносы строк в конце
        while (!result.empty() && (result.back() == '\n' || result.back() == '\r')) {
            result.pop_back();
        }
        return result;
    }

// Функция для кроссплатформенного определения пути к директории WPB
fs::path getWpbRootPath() {
    // 1. Windows
#if defined(_WIN32)
    char path[MAX_PATH];
    // Получаем полный путь к текущему исполняемому файлу
    if (GetModuleFileNameA(NULL, path, MAX_PATH) > 0) {
        // Возвращаем родительскую директорию (где находится WPB и WPG)
        return fs::path(path).parent_path();
    }

    // 2. macOS
#elif defined(__APPLE__)
    uint32_t buf_size = 0;
    _NSGetExecutablePath(nullptr, &buf_size);

    if (buf_size > 0) {
        std::vector<char> buf(buf_size);
        if (_NSGetExecutablePath(buf.data(), &buf_size) == 0) {
            // fs::canonical разрешает симлинки и возвращает абсолютный путь
            return fs::canonical(fs::path(buf.data())).parent_path();
        }
    }

    // 3. Linux (и большинство POSIX-систем)
#elif defined(__linux__)
    char path[PATH_MAX];
    // readlink читает симлинк /proc/self/exe
    ssize_t len = readlink("/proc/self/exe", path, sizeof(path) - 1);
    if (len != -1) {
        path[len] = '\0';
        // Возвращаем родительскую директорию
        return fs::path(path).parent_path();
    }
#endif

    // Возврат заглушки в случае ошибки или неизвестной платформы
    std::cerr << "      ❌ ОШИБКА: Не удалось определить путь к исполняемому файлу. Используется заглушка." << std::endl;
    return "/path/to/executables_dir_FALLBACK";
}
}

// !!! ВАЖНО: Определите фактический путь к общей директории, где находятся WPB и WPG.
// В реальном проекте эта константа должна быть задана в runtime (например, через argv[0]
// запущенного WPB) и указывать на директорию, содержащую исполняемый файл "wpg".
const fs::path WPB_ROOT_PATH = getWpbRootPath();

// Утилита для получения команды wpg с полным путем
std::string getWpgCommand();
std::string getWpmCommand();
/**
 * @brief Базовый абстрактный класс для пайплайна сборки.
 */
class PlatformBuildPipeline {
public:
    PlatformBuildPipeline(const fs::path& projectPath, const std::string& platformName)
        : projectPath_(projectPath), m_nativeProjectPath(projectPath / "native"), platformName_(platformName) {}

    virtual ~PlatformBuildPipeline() = default;

    virtual bool runProjectInstallDependencies() {
        return executeCommand(getWpmCommand() + " install " + m_nativeProjectPath.string(), "Установка зависимостей.");
    }

    /**
     * @brief Запускает весь пайплайн сборки для платформы.
     * @return true в случае успеха.
     */
    bool runPipeline() {
        std::cout << "\n--- Начало сборки для платформы '" << platformName_ << "' ---" << std::endl;

        //!runProjectGeneration() ||
        if (
            !runProjectInstallDependencies() ||
            !copyRequiredDependencies() ||
            !runCMakeAndCompile() ||
            !cookAssets() ||
            !packageDependencies() ||
            !createDistributionPackage())
        {
            std::cerr << "\n❌ КРИТИЧЕСКАЯ ОШИБКА: Сборка для платформы '" << platformName_ << "' провалена." << std::endl;
            return false;
        }

        std::cout << "--- 🎉 Успешное завершение сборки для '" << platformName_ << "' ---\n" << std::endl;
        return true;
    }

protected:
    // Абстрактные шаги пайплайна (должны быть реализованы потомками)
    virtual bool runProjectGeneration() = 0;
    virtual bool runCMakeAndCompile() = 0;
    virtual bool cookAssets() = 0;
    virtual bool packageDependencies() = 0;
    virtual bool createDistributionPackage() = 0; // Предполагается, что эта функция теперь внутри класса
    virtual bool copyRequiredDependencies() {
        return true;
    }

protected:
    const fs::path projectPath_;
    const fs::path m_nativeProjectPath;
    const std::string platformName_;

    /**
         * @brief (Виртуальный) Генерирует временные файлы, необходимые для конфигурации.
         * @details Каждая платформа переопределяет этот метод для создания своих
         * специфичных файлов (например, toolchain или скрипты для бандла).
         * @param tempDir Директория, в которую следует поместить файлы.
         * @return true в случае успеха, иначе false.
         */
    virtual bool generateTemporaryFiles(const fs::path& projectPath, const fs::path& tempDir);

public:
    // Вспомогательный метод для выполнения команд (можно сделать общим)
    static bool executeCommand(const std::string& cmd, const std::string& stepName) {
        std::cout << "      - Выполнение: " << cmd << std::endl;
        // В реальном коде:
        if (std::system(cmd.c_str()) != 0) {
            std::cerr << "      ❌ ОШИБКА: Шаг '" << stepName << "' завершился с ошибкой." << std::endl;
            return false;
        }
        // В демо-коде всегда true:
        return true;
    }
};
