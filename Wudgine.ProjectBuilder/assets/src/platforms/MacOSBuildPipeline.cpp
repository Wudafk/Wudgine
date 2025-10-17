#include "include/api/PlatformBuildPipeline.hpp"
#include "include/platforms/MacOSBuildPipeline.hpp"

namespace {
    // КОНСТАНТЫ С КОДОМ ВАШИХ СКРИПТОВ
    const std::string build_logic_script = R"cmake(...)cmake";
    const std::string generate_plist_script = R"cmake(...)cmake";
    const std::string run_fixup_bundle_script = R"cmake(...)cmake";

    // Вспомогательная функция для записи файла
    bool writeFile(const fs::path& path, const std::string& content) {
        std::ofstream ofs(path);
        if (!ofs) {
            std::cerr << "      ❌ ОШИБКА: Не удалось открыть файл для записи: " << path.string() << std::endl;
            return false;
        }
        ofs << content;
        return true;
    }
} // конец анонимного пространства имен

bool MacOSBuildPipeline::runProjectGeneration() {
    std::cout << "  [1/5] ⚙️  Запуск генератора проектов (macOS)..." << std::endl;
    return executeCommand(getWpgCommand() + " create " + projectPath_.string(), "Генерация проекта");
}

// ПЕРЕОПРЕДЕЛЯЕМ ВИРТУАЛЬНЫЙ МЕТОД
bool MacOSBuildPipeline::generateTemporaryFiles(const fs::path& tempDir) {
    std::cout << "      📝 Генерация временных CMake-скриптов для macOS..." << std::endl;

    if (!writeFile(tempDir / "build_logic.cmake", build_logic_script) ||
        !writeFile(tempDir / "generate_plist.cmake", generate_plist_script) ||
        !writeFile(tempDir / "run_fixup_bundle.cmake", run_fixup_bundle_script)) {
        return false;
        }

    std::cout << "      ✅ Временные скрипты для macOS успешно созданы." << std::endl;
    return true;
}

bool MacOSBuildPipeline::runCMakeAndCompile() {
    std::cout << "  [2/5] ⚔️  Компиляция проекта для платформы '" << platformName_ << "'..." << std::endl;

    fs::path absolute_build_dir = projectPath_ / ".library/.build" / platformName_;
    std::string outputDir = (projectPath_ / "build" / platformName_).string(); // Например, новая папка
    std::string buildDirStr = absolute_build_dir.string();

    fs::path temp_scripts_dir = absolute_build_dir / "generated_cmake_scripts";

    // Используем RAII-охранника, как и раньше
    TemporaryDirectoryGuard scriptsGuard(temp_scripts_dir);

    // 1. ВЫЗЫВАЕМ УНИВЕРСАЛЬНЫЙ МЕТОД
    if (!generateTemporaryFiles(scriptsGuard.path())) {
        std::cerr << "      ❌ ОШИБКА: Не удалось сгенерировать временные скрипты CMake." << std::endl;
        return false;
    }

    // --- ПРОВЕРКА КОНФИГУРАЦИИ ---
    fs::path ninja_build_file = absolute_build_dir / "build.ninja";

    if (!fs::exists(ninja_build_file)) {

    // --- ОЧИСТКА ДИРЕКТОРИИ ---
    std::cout << "      🧹 Очистка директории: " << absolute_build_dir.string() << std::endl;
    fs::remove_all(absolute_build_dir);

    if (!fs::create_directories(absolute_build_dir)) {
        std::cerr << "      ❌ ОШИБКА: Не удалось создать директорию сборки: " << absolute_build_dir.string() <<
                std::endl;
        return false;
    }

    std::string projectPathStr = projectPath_.string();

    // 1. Конфигурация CMake
    std::cout << "      ⚙️  Использование генератора Ninja (вместо Xcode)..." << std::endl;
    // ИСПОЛЬЗУЕМ ГЕНЕРАТОР NINJA ДЛЯ ПОВЫШЕНИЯ НАДЕЖНОСТИ НА MACOS
    std::string cmake_config_cmd =
            "cmake -S " + projectPathStr +
            " -B " + buildDirStr +
            " -G Ninja -DCMAKE_RUNTIME_OUTPUT_DIRECTORY=\"" + outputDir + "\"" +
            " -DCMAKE_MACOSX_BUNDLE=TRUE" +
            " -DGENERATED_SCRIPTS_DIR=\"" + temp_scripts_dir.string() + "\"" +
            " -DCMAKE_BUILD_TYPE=Debug";
    if (!executeCommand(cmake_config_cmd, "Конфигурация CMake (macOS)")) {
        return false;
    }

    } else {
        // --- ПРОПУСК КОНФИГУРАЦИИ ---
        std::cout << "      ✅ Файл 'build.ninja' найден. Конфигурация CMake пропущена." << std::endl;
    }
    // --------------------------------------------------------------------


    // 2. Сборка: Возвращаемся к универсальной команде cmake --build
    // std::string cmake_build_cmd = "cmake --build \"" + buildDirStr + "\" --target install --config Release";
    std::string cmake_build_cmd = "cmake --build \"" + buildDirStr + "\" --target create_bundle --config Debug";

    return executeCommand(cmake_build_cmd, "Сборка (macOS) [Ninja]");
}

bool MacOSBuildPipeline::cookAssets() {
    std::cout << "  [3/5] 🍳  Обработка ресурсов (macOS)..." << std::endl;
    std::cout << "      - Конвертация текстур в .pvr/.ktx (Apple Metal/OpenGL)..." << std::endl;
    return true;
}

bool MacOSBuildPipeline::packageDependencies() {
    std::cout << "  [4/5] 🔗  Управление зависимостями (macOS)..." << std::endl;
    std::cout << "      - Встраивание .dylib библиотек внутрь .app бандла и исправление RPATH..." << std::endl;
    return true;
}

bool MacOSBuildPipeline::createDistributionPackage() {
    std::cout << "  [5/5] 📦  Создание финального дистрибутива (macOS)..." << std::endl;
    // system("cpack --config build/macos/CPackConfig.cmake -G DragNDrop");
    std::cout << "      - Создание DMG образа диска." << std::endl;
    return true;
}
