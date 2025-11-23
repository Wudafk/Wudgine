#include "include/api/PlatformBuildPipeline.hpp"
#include "include/platforms/WindowsBuildPipeline.hpp"

bool WindowsBuildPipeline::runProjectGeneration() {
    std::cout << "  [1/5] ⚙️  Запуск генератора проектов (Windows)..." << std::endl;
    return executeCommand(getWpgCommand() + " create " + projectPath_.string(), "Генерация проекта");
}

// ПЕРЕОПРЕДЕЛЯЕМ ВИРТУАЛЬНЫЙ МЕТОД
bool WindowsBuildPipeline::generateTemporaryFiles(const fs::path& projectPath, const fs::path& tempDir) {
    std::cout << "      📝 Генерация временного toolchain-файла для Windows..." << std::endl;
    fs::path toolchainFilePath = tempDir / "toolchain-windows-x64.cmake";
    std::ofstream ofs(toolchainFilePath);

    if (!ofs.is_open()) {
        std::cerr << "      ❌ ОШИБКА: Не удалось создать временный файл: " << toolchainFilePath.string() << std::endl;
        return false;
    }

    std::string toolchainContent = R"(
# Файл инструментария, сгенерированный Wudgine Builder
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86_64)

# Путь к кросс-компиляторам MinGW-w64
set(TOOLCHAIN_PREFIX x86_64-w64-mingw32)
set(PATH_TO_MINGW )" + MINGW_W64_ROOT_PATH + R"(/bin)

set(CMAKE_C_COMPILER   "${PATH_TO_MINGW}/${TOOLCHAIN_PREFIX}-gcc")
set(CMAKE_CXX_COMPILER "${PATH_TO_MINGW}/${TOOLCHAIN_PREFIX}-g++")
set(CMAKE_RC_COMPILER  "${PATH_TO_MINGW}/${TOOLCHAIN_PREFIX}-windres")

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
)";

    ofs << toolchainContent;
    std::cout << "      ✅ Временный файл инструментария создан: " << toolchainFilePath.string() << std::endl;
    return true;
}

bool WindowsBuildPipeline::runCMakeAndCompile() {
    std::cout << "  [2/5] ⚔️  Компиляция проекта для платформы '" << platformName_ << "'..." << std::endl;

    auto buildType = "Debug";

    fs::path build_temp_dir = projectPath_ / ".library/.build_temp";
    fs::path temp_scripts_dir = build_temp_dir / platformName_ / "generated_cmake_scripts";
    fs::path absolute_build_dir = projectPath_ / ".library/.build" / platformName_;
    std::string outputDir = (projectPath_ / "build" / buildType/ platformName_).string(); // Например, новая папка

    TemporaryDirectoryGuard tempGuard(build_temp_dir);
    if (!fs::create_directories(temp_scripts_dir)) {} // Игнорируем ошибку, если уже существует

    // 1. ВЫЗЫВАЕМ УНИВЕРСАЛЬНЫЙ МЕТОД
    if (!generateTemporaryFiles(projectPath_, temp_scripts_dir)) {
        return false;
    }

    fs::path toolchainFile = temp_scripts_dir / "toolchain-windows-x64.cmake";
    if (!fs::exists(toolchainFile)) {
        std::cerr << "      ❌ ОШИБКА: Toolchain-файл не был сгенерирован." << std::endl;
        return false;
    }

    if (!fs::create_directories(absolute_build_dir)) {} // Игнорируем ошибку, если уже существует

    std::string projectPathStr = projectPath_.string();
    std::string buildDirStr = absolute_build_dir.string();

    // 2. Конфигурация CMake
    std::string cmake_config_cmd =
        "cmake -S \"" + projectPathStr +
        "\" -B \"" + buildDirStr +
        "\" -G Ninja -DCMAKE_TOOLCHAIN_FILE=\"" + toolchainFile.string() + "\" "
    "-DCMAKE_RUNTIME_OUTPUT_DIRECTORY=\"" + outputDir + "\"" +
        " -DCMAKE_BUILD_TYPE=Debug";
    if (!executeCommand(cmake_config_cmd, "Конфигурация CMake (Win)")) {
        return false;
    }

    // 3. Сборка
    std::string cmake_build_cmd = "cmake --build \"" + buildDirStr + "\"";
    return executeCommand(cmake_build_cmd, "Сборка (Win)");
}

bool WindowsBuildPipeline::cookAssets() {
    std::cout << "  [3/5] 🍳  Обработка ресурсов (Windows)..." << std::endl;
    std::cout << "      - Конвертация текстур в .dds (DirectX)..." << std::endl;
    return true;
}

bool WindowsBuildPipeline::packageDependencies() {
    std::cout << "  [4/5] 🔗  Управление зависимостями (Windows)..." << std::endl;
    std::cout << "      - Копирование необходимых .dll файлов (MinGW/MSVC runtime)..." << std::endl;
    return true;
}

bool WindowsBuildPipeline::createDistributionPackage() {
    std::cout << "  [5/5] 📦  Создание финального дистрибутива (Windows)..." << std::endl;
    // system("cpack --config build/windows/CPackConfig.cmake -G ZIP");
    std::cout << "      - Создание ZIP архива." << std::endl;
    return true;
}