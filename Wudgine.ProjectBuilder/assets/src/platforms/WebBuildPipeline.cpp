#include "include/api/PlatformBuildPipeline.hpp"
#include "include/platforms/WebBuildPipeline.hpp"

#include <map>

// НОВАЯ функция для генерации конфигурационного файла
fs::path generateEmscriptenConfigFile(const fs::path& tempDir, const std::map<std::string, std::string>& params) {
    fs::path configFile = tempDir / "emscripten_config.cmake";
    std::ofstream ofs(configFile);
    if (!ofs) {
        std::cerr << "      ❌ ОШИБКА: Не удалось создать временный файл конфигурации: " << configFile.string() << std::endl;
        return "";
    }

    ofs << "# Файл конфигурации Emscripten, сгенерированный WPB\n";
    for (const auto& [key, value] : params) {
        // Экранируем кавычки в значении, если они есть
        std::string escaped_value = value;
        // ... (логика экранирования при необходимости)
        ofs << "set(" << key << " \"" << escaped_value << "\" CACHE STRING \"WPB Generated\")\n";
    }

    std::cout << "      ✅ Временный файл конфигурации Emscripten создан." << std::endl;
    return configFile;
}

/**
 * @brief Проверяет наличие Emscripten SDK и при необходимости устанавливает его.
 * @return Путь к корневой директории SDK или пустой путь в случае ошибки.
 */
fs::path getAndSetupEmscriptenSdkPath(const fs::path& projectPath, const fs::path& wpbRootPath) {
    // 1. Проверка переменной окружения EMSDK_ROOT (самый высокий приоритет)
    const char* emsdk_root_env = std::getenv("EMSDK_ROOT");
    if (emsdk_root_env != nullptr) {
        fs::path emsdk_path(emsdk_root_env);
        if (fs::exists(emsdk_path / "upstream/emscripten/cmake/Modules/Platform/Emscripten.cmake")) {
            std::cout << "      ✅ Emscripten SDK найден через переменную окружения EMSDK_ROOT: " << emsdk_path.string() << std::endl;
            return emsdk_path;
        }
    }

    // 2. Запуск скрипта-помощника для проверки или установки
    std::cout << "      - Проверка/установка Emscripten SDK через скрипт-помощник..." << std::endl;
    fs::path python_script_path = wpbRootPath / "setup_emsdk.py";
    if (!fs::exists(python_script_path)) {
        std::cerr << "      ❌ ОШИБКА: Скрипт-установщик 'setup_emsdk.py' не найден." << std::endl;
        return "";
    }

    fs::path target_install_dir = projectPath / ".library/emsdk";
    std::string command = "python3 \"" + python_script_path.string() + "\" \"" + target_install_dir.string() + "\"";

    // --- ИСПРАВЛЕНИЕ ЗДЕСЬ ---
    // Выполняем команду и ЗАХВАТЫВАЕМ её вывод, а не просто запускаем
    // std::string verified_sdk_path_str = executeCommandAndCaptureOutput(command);

    if (!PlatformBuildPipeline::executeCommand(command, "yes")) {
        std::cerr << "      ❌ ОШИБКА: Скрипт установки SDK не вернул путь. Проверьте лог на ошибки Python." << std::endl;
        return "";
    }
    // if (verified_sdk_path_str.empty()) {
    //     std::cerr << "      ❌ ОШИБКА: Скрипт установки SDK не вернул путь. Проверьте лог на ошибки Python." << std::endl;
    //     return "";
    // }

    // fs::path verified_sdk_path(verified_sdk_path_str);
    //
    // // 3. Финальная проверка, что путь, возвращенный скриптом, корректен
    // if (fs::exists(verified_sdk_path / "upstream/emscripten/cmake/Modules/Platform/Emscripten.cmake")) {
    //     std::cout << "      ✅ SDK успешно верифицирован по пути: " << verified_sdk_path.string() << std::endl;
    //     return verified_sdk_path;
    // }
    //
    // std::cerr << "      ❌ ОШИБКА: Скрипт вернул путь '" << verified_sdk_path.string() << "', но он некорректен или не содержит нужных файлов." << std::endl;
    // std::cout <<"Lal : verified_sdk_path_str = " << verified_sdk_path_str << std::endl;
    return "";
}

// Вспомогательная функция для получения пути к Emscripten SDK из переменной окружения
fs::path getEmscriptenSdkPath() {
    const char* emsdk_root = std::getenv("EMSDK_ROOT");
    if (emsdk_root == nullptr) {
        return "";
    }
    return fs::path(emsdk_root);
}


bool WebBuildPipeline::runProjectGeneration() {
    std::cout << "  [1/5] ⚙️  Запуск генератора проектов (WebGPU/Browser)..." << std::endl;
    return executeCommand(getWpgCommand() + " create " + projectPath_.string(), "Генерация проекта");
}





bool WebBuildPipeline::runCMakeAndCompile() {
    std::cout << "  [2/5] ⚔️  Компиляция проекта для платформы '" << platformName_ << "' (WebAssembly)..." << std::endl;

    fs::path wpbRootPath;
    // Добавьте логику для получения WPB_ROOT_PATH, если она необходима
    // if (::getWpbRootPath(wpbRootPath) != 0) { /*...*/ }

    fs::path emsdkPath = "/Users/novaeiz/Wudafk/GameDev/Wudgine/Wudgine.Hub/.library/emsdk/emsdk-main";
    getAndSetupEmscriptenSdkPath(projectPath_, WPB_ROOT_PATH);
    // if (emsdkPath.empty()) {
    //     std::cerr << "      ❌ ОШИБКА: Не удалось найти или настроить Emscripten SDK." << std::endl;
    //     return false;
    // }
    auto buildType = "Debug";
    fs::path buildDir = projectPath_ / ".library/.build" / buildType / platformName_;
    // 💡 Директория для временных файлов
    fs::path temp_scripts_dir = buildDir / "temp_config";

    // 1. Создаем "охранника"
    TemporaryDirectoryGuard tempGuard(temp_scripts_dir);

    // 2. Собираем все наши параметры в map
    std::map<std::string, std::string> cmake_params;
    cmake_params["CMAKE_TOOLCHAIN_FILE"] = emsdkPath.string() + "/upstream/emscripten/cmake/Modules/Platform/Emscripten.cmake";
    cmake_params["CMAKE_MAKE_PROGRAM"] = "/opt/homebrew/bin/ninja"; // Пример, лучше определять динамически
    cmake_params["CMAKE_RUNTIME_OUTPUT_DIRECTORY"] = (projectPath_ / "build" / buildType / platformName_).string();
    cmake_params["CMAKE_TRY_COMPILE_TARGET_TYPE"] = "STATIC_LIBRARY";
    cmake_params["PLATFORM_WEB"] = "1";
    cmake_params["PYTHON_EXECUTABLE"] = emsdkPath.string() + "/node/18.15.0_64bit/bin/python";
    cmake_params["CMAKE_C_COMPILER"] = emsdkPath.string() + "/upstream/emscripten/emcc";
    cmake_params["CMAKE_CXX_COMPILER"] = emsdkPath.string() + "/upstream/emscripten/em++";
    cmake_params["CMAKE_OSX_SYSROOT"] = ""; // Очистка флагов хоста
    cmake_params["CMAKE_OSX_ARCHITECTURES"] = "";
    cmake_params["CMAKE_EXE_LINKER_FLAGS"] = "-s USE_WEBGPU=1 -s USE_GLFW=3 -s ASYNCIFY -s ALLOW_MEMORY_GROWTH=1 --no-cache";
    cmake_params["CMAKE_BUILD_TYPE"] = buildType;

    // 3. Генерируем файл
    fs::path configFile = generateEmscriptenConfigFile(tempGuard.path(), cmake_params);
    if (configFile.empty()) {
        return false;
    }

    // 4. Команда CMake становится НАМНОГО чище!
    // Используем флаг -C для загрузки кеш-файла
    std::string cmake_config_cmd = "EMSDK=\"" + emsdkPath.string() + "\" cmake -S \"" + projectPath_.string() +
                                   "\" -B \"" + buildDir.string() + "\" -G Ninja " +
                                   " -C \"" + configFile.string() + "\"";

    if (!executeCommand(cmake_config_cmd, "Конфигурация CMake (Emscripten)")) {
        return false;
    }

    std::string cmake_build_cmd = "cmake --build \"" + buildDir.string() + "\"";

    // 5. tempGuard всё почистит
    return executeCommand(cmake_build_cmd, "Сборка (Emscripten)");
}

bool WebBuildPipeline::cookAssets() {
    std::cout << "  [3/5] 🍳  Обработка ресурсов (WebGPU/Browser)..." << std::endl;
    std::cout << "      - Конвертация текстур в .ktx2/BasisU (оптимально для WebGPU)..." << std::endl;
    // Здесь может быть вызов утилиты для компрессии текстур
    return true;
}

bool WebBuildPipeline::packageDependencies() {
    std::cout << "  [4/5] 🔗  Управление зависимостями (WebGPU/Browser)..." << std::endl;
    std::cout << "      - Копирование JS-хелперов, CSS стилей и других веб-ассетов..." << std::endl;
    // Например, копирование `index.html`, `style.css` в папку сборки
    return true;
}

bool WebBuildPipeline::createDistributionPackage() {
    std::cout << "  [5/5] 📦  Создание финального дистрибутива (WebGPU/Browser)..." << std::endl;
    std::string outputDir = (projectPath_ / "build" / platformName_).string();
    std::cout << "      - Финальный пакет (.html, .js, .wasm) готов в папке: " << outputDir << std::endl;
    std::cout << "      - Запустите локальный веб-сервер в этой директории для тестирования." << std::endl;
    return true;
}