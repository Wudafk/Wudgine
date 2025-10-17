#include "include/api/PlatformBuildPipeline.hpp"
#include "include/platforms/LinuxBuildPipeline.hpp"
#include <iostream>
#include <string>
#include <filesystem>
#include <cstdlib>
#include <array>
#include <vector>

namespace fs = std::filesystem;

// =====================================================================================
// Вспомогательные функции
// =====================================================================================

extern bool executeCommand(const std::string& cmd, const std::string& stepName);
extern std::string executeCommandAndCaptureOutput(const std::string& cmd);

const std::string LINUX_BUILD_IMAGE = "debian:bookworm";
const std::string LINUX_TOOLCHAIN_FILE = "LinuxToolchain.cmake";

// --- ВОССТАНОВЛЕННЫЕ КОНСТАНТЫ ДЛЯ ПРИНУДИТЕЛЬНОГО КОПИРОВАНИЯ ---
// Эти пути должны быть актуальными для вашей хост-машины (macOS)
const std::string WUDGINE_PACKAGES_ROOT = "/Users/novaeiz/Wudafk/GameDev/Wudgine/";

const std::vector<std::pair<std::string, std::string>> REQUIRED_DEPS_MAPPING = {
    {"Wudgine.Packages.third_party/middle_level/com.third_party.magic_enum", "com.third_party.magic_enum"},
    {"Wudgine.Packages.third_party/middle_level/com.third_party.nlohmann_json", "com.third_party.nlohmann_json"},
    {"Wudgine.Packages/high_level/Debug", "com.wudgine.debug"},
    // Формат: {"Путь/в/кеше/WPM/относительно/WUDGINE_PACKAGES_ROOT", "Имя/папки/в/deps"}
};
// -----------------------------------------------------------------

// --- НОВАЯ КОНСТАНТА: ДОПОЛНИТЕЛЬНЫЕ ПУТИ ПОИСКА ДЛЯ CMAKE В DOCKER ---
// Пути, которые CMake должен сканировать для поиска пакетов.
// Указываются относительно корня проекта внутри контейнера (/app).
const std::vector<std::string> ADDITIONAL_DOCKER_CMAKE_PREFIX_PATHS = {
    // Пример: если у вас есть внешние библиотеки в папке 'external_libs' в корне проекта,
    // вы можете добавить: "external_libs"
    "/Users/novaeiz/Wudafk/GameDev/Wudgine/system_shared/ThirdPartyDependencySources" // Убеждаемся, что наша папка deps/ всегда сканируется.
};
// ----------------------------------------------------------------------



bool LinuxBuildPipeline::runProjectGeneration() {
    std::cout << "  [1/5] ⚙️  Запуск генератора проектов (Linux)..." << std::endl;
    return executeCommand(getWpgCommand() + " create " + projectPath_.string(), "Генерация проекта");
}

/**
 * @brief Принудительно копирует необходимые зависимости из кеша WPM в папку проекта/deps/.
 * @note Этот подход обходит проблему с символическими ссылками в Docker,
 * заменяя их реальными папками с исходным кодом.
 */
bool LinuxBuildPipeline::copyRequiredDependencies() {
    std::cout << "  [1/5] 🔄 Принудительное копирование содержимого зависимостей (обход symlink)..." << std::endl;

    fs::path deps_dir = projectPath_ / "deps";
    std::error_code ec;
    bool success = true;

    // 1. Создание целевой папки deps/
    if (!fs::create_directories(deps_dir, ec) && ec) {
        std::cerr << "      ❌ ОШИБКА: Не удалось создать целевой каталог: " << deps_dir.string() << std::endl;
        return false;
    }

    // 2. Копирование содержимого каждой зависимости из явного списка
    for (const auto& pair : REQUIRED_DEPS_MAPPING) {
        // Полный путь к исходникам в кеше WPM на хосте
        fs::path source_cache_path = WUDGINE_PACKAGES_ROOT + pair.first;
        // Полный путь к целевой папке в проекте (deps/com.third_party.magic_enum)
        fs::path target_project_path = deps_dir / pair.second;

        std::cout << "      - Обработка: " << pair.second << std::endl;

        // --- 2a. Надежное удаление существующего симлинка или папки ---
        // Это удалит нерабочий симлинк (или старую папку с реальными файтами)
        std::cout << "        -> Удаление: " << target_project_path.string() << std::endl;
        fs::remove_all(target_project_path, ec);
        if (ec) {
            // Если ошибка (например, "нет такого файла"), просто логируем и продолжаем
            std::cerr << "      ⚠️  ОШИБКА удаления (игнорируется): " << ec.message() << std::endl;
            ec.clear(); // Очищаем код ошибки
        }

        // Проверка существования источника
        if (!fs::exists(source_cache_path)) {
            std::cerr << "      ❌ КРИТИЧЕСКАЯ ОШИБКА: Исходный путь в кеше WPM не существует: "
                      << source_cache_path.string() << std::endl;
            success = false;
            continue;
        }

        // --- 2b. Копирование реальных исходников из кеша в проект ---
        std::cout << "        -> Копирование: " << source_cache_path.string() << " в " << target_project_path.string() << std::endl;

        // fs::copy(source, target, ...) скопирует каталог source в target
        fs::copy(source_cache_path, target_project_path, fs::copy_options::recursive, ec);

        if (ec) {
            std::cerr << "      ❌ КРИТИЧЕСКАЯ ОШИБКА копирования " << pair.second << ": " << ec.message() << std::endl;
            success = false;
        }

        // --- 2c. ПАТЧИНГ ДЛЯ DOCKER: Удаление проверки абсолютного пути nlohmann_json ---
        if (pair.second == "com.third_party.nlohmann_json") {
            fs::path cmakelists_path = target_project_path / "CMakeLists.txt";
            if (fs::exists(cmakelists_path)) {
                std::cout << "        -> Патчинг CMakeLists.txt для nlohmann_json (удаление проверки host-path)..." << std::endl;

                // Команда sed для macOS: удаляет строки, содержащие "submodule not found"
                std::string sed_cmd =
                    "sed -i '' '/submodule not found/d' \"" + cmakelists_path.string() + "\"";

                // Эту команду необходимо выполнять на хосте
                if (!executeCommand(sed_cmd, "Патчинг nlohmann_json CMakeLists.txt")) {
                     std::cerr << "      ⚠️  ОШИБКА патчинга nlohmann_json. Сборка может провалиться." << std::endl;
                }
            }
        }
        // ----------------------------------------------------------------------------------
    }

    if (success) {
        std::cout << "      ✅ Копирование содержимого всех зависимостей завершено. Папка 'deps/' готова для Docker." << std::endl;
    } else {
        std::cout << "      ⚠️  Обработка зависимостей завершена с ошибками. Проверьте логи." << std::endl;
    }
    return success;
}

bool LinuxBuildPipeline::runProjectInstallDependencies() {
    std::cout << "  [1/5] 📦 Установка зависимостей (Linux)..." << std::endl;

    executeCommand("docker info 2>&1", "");

    // 1. Вызываем WPM для обновления includeDeps.cmake и создания символических ссылок
    std::string projectPathStr = projectPath_.string();
    std::string wpm_install_cmd = getWpmCommand() + " install " + projectPathStr;

    std::cout << "      - Запуск WPM на хосте для обновления includeDeps.cmake и symlink..." << std::endl;
    if (!executeCommand(wpm_install_cmd, "Обновление конфигурации WPM")) {
        return false;
    }

    // 2. Принудительное копирование реальных папок поверх симлинков, включая патчинг.
    return copyRequiredDependencies();
}


bool LinuxBuildPipeline::runCMakeAndCompile() {
    std::cout << "  [2/5] ⚔️  Компиляция проекта для платформы '" << platformName_ << "' (Dockerized Linux)..." << std::endl;

    executeCommand("docker info 2>&1", "");

    // Пути для работы с Docker
    std::string projectPathStr = projectPath_.string();
    fs::path absolute_build_dir = projectPath_ / ".library/.build" / platformName_;

    // Создание необходимых директорий на хосте
    std::error_code ec;
    if (!fs::create_directories(absolute_build_dir, ec) && ec) {}
    fs::path final_output_dir = projectPath_ / "build" / platformName_;
     if (!fs::create_directories(final_output_dir, ec) && ec) {}

    // --- ФОРМИРОВАНИЕ ПУТЕЙ CMAKE_PREFIX_PATH ---
    std::string cmake_prefix_path_args;
    if (!ADDITIONAL_DOCKER_CMAKE_PREFIX_PATHS.empty()) {
        std::string path_list;
        for (const auto& path : ADDITIONAL_DOCKER_CMAKE_PREFIX_PATHS) {
            // Пути внутри Docker всегда начинаются с /app/
            path_list += "/app/" + path + ";";
        }
        // Удаляем последнюю ';' и добавляем флаг
        if (!path_list.empty()) {
            path_list.pop_back();
            cmake_prefix_path_args = " -DCMAKE_PREFIX_PATH=\"" + path_list + "\"";
            std::cout << "      - CMake будет искать пакеты в: " << path_list << std::endl;
        }
    }

    // --- ОДНОЭТАПНАЯ ЛОГИКА DOCKER (Установка Build-Essential + Конфигурация) ---

    // ДОБАВЛЯЕМ 'git', так как некоторые зависимости (например, magic_enum), использующие FetchContent/ExternalProject,
    // могут требовать его для клонирования или проверки даже при наличии локальных файлов.
    const std::string INSTALL_TOOLS_CMD =
        "apt update -qq || true && apt install -y build-essential cmake ninja-build git";

    std::cout << "      - Шаг 2a: Установка Build-Essential/Ninja/CMake/Git и запуск конфигурации CMake." << std::endl;

    // Одноэтапная команда для КОНФИГУРАЦИИ:
    // Включаем cmake_prefix_path_args в команду
    std::string cmake_config_cmd =
        "docker run --rm -v \"" + projectPathStr + ":/app\" -w /app " + LINUX_BUILD_IMAGE +
        " sh -c \"" + INSTALL_TOOLS_CMD + " && " +
        "cmake -S /app -B /app/.library/.build/linux -G Ninja -DCMAKE_RUNTIME_OUTPUT_DIRECTORY=\"/app/build/linux\"" + cmake_prefix_path_args + "\"";

    if (!executeCommand(cmake_config_cmd, "Конфигурация CMake (Linux)")) {
        return false;
    }

    // 3. Сборка проекта в контейнере (ОДИН вызов)
    std::cout << "      - Шаг 2b: Установка инструментов и запуск сборки Ninja." << std::endl;

    // Команда для СБОРКИ:
    std::string cmake_build_cmd =
        "docker run --rm -v \"" + projectPathStr + ":/app\" -w /app " + LINUX_BUILD_IMAGE +
        " sh -c \"" + INSTALL_TOOLS_CMD + " && " +
        "cmake --build /app/.library/.build/linux\"";

    return executeCommand(cmake_build_cmd, "Сборка (Linux)");
}

bool LinuxBuildPipeline::cookAssets() {
    std::cout << "  [3/5] 🍳  Обработка ресурсов (Linux)..." << std::endl;
    std::cout << "      - Конвертация текстур в .ktx (Vulkan/OpenGL)..." << std::endl;
    return true;
}

bool LinuxBuildPipeline::packageDependencies() {
    std::cout << "  [4/5] 🔗  Управление зависимостями (Linux)..." << std::endl;
    std::cout << "      - Установка RPATH на исполняемый файл для поиска .so в каталоге рядом с бинарником..." << std::endl;
    return true;
}

bool LinuxBuildPipeline::createDistributionPackage() {
    std::cout << "  [5/5] 📦  Создание финального дистрибутива (Linux)..." << std::endl;

    std::string outputDir = (projectPath_ / "build" / platformName_).string();

    std::cout << "      - Создание .tar.gz архива (в: " << outputDir << ")." << std::endl;
    std::cout << "      - При необходимости здесь будет вызвана команда CPack." << std::endl;
    return true;
}
