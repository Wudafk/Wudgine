#include "include/api/PlatformBuildPipeline.hpp"
#include "include/platforms/WebBuildPipeline.hpp"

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

    // Получение путей
    std::string emsdkPathStr = emsdkPath.string();
    std::string buildDirStr = projectPath_.string() + "/.library/.build/" + buildType + "/" + platformName_;
    std::string projectPathStr = projectPath_.string();
    std::string EMSCRIPTEN_ROOT_PATH = emsdkPathStr + "/upstream/emscripten";
    std::string toolchainFileStr = EMSCRIPTEN_ROOT_PATH + "/cmake/Modules/Platform/Emscripten.cmake";
    std::string outputDirStr = projectPath_.string() + "/build/" + buildType + "/" + platformName_;

    // Пути, взятые из вашего лога
    std::string ninjaPathStr = "/opt/homebrew/bin/ninja";
    std::string pythonPathStr = emsdkPathStr + "/node/18.15.0_64bit/bin/python";
    std::string c_compilerPathStr = emsdkPathStr + "/upstream/emscripten/emcc";
    std::string cxx_compilerPathStr = emsdkPathStr + "/upstream/emscripten/em++";

    // 2. Конфигурация CMake
    std::cout << "      - Запуск CMake с явным указанием Python и компиляторов (C/C++)." << std::endl;

    // Флаги, специфичные для Emscripten (ПРЕИМУЩЕСТВЕННО ЛИНКЕРНЫЕ)
    // Теперь они будут только в CMAKE_EXE_LINKER_FLAGS
    std::string emLinkerFlags = "-s USE_WEBGPU=1 -s USE_GLFW=3 -s ASYNCIFY -s ALLOW_MEMORY_GROWTH=1 --no-cache";

    // 💡 АГРЕССИВНОЕ ИСПРАВЛЕНИЕ: Очистка флагов хоста, чтобы избежать ошибки -arch и -isysroot
    // 1. Очистка стандартных флагов инициализации.
    // 2. Очистка переменных macOS, которые инжектируют -arch и -isysroot.
    std::string cleanHostFlags =
        std::string("") + " -DCMAKE_C_FLAGS_INIT=\"\"" +
        " -DCMAKE_CXX_FLAGS_INIT=\"\"" +
        " -DCMAKE_OSX_SYSROOT=\"\"" +          // Убираем -isysroot
        " -DCMAKE_OSX_ARCHITECTURES=\"\"";     // Убираем -arch arm64

    std::string cmake_config_cmd = "EMSDK=\"" + emsdkPathStr + "\" cmake -S \"" + projectPathStr + "\" -B \"" + buildDirStr + "\" -G Ninja " +
        " -DCMAKE_TOOLCHAIN_FILE=\"" + toolchainFileStr + "\"" +
        " -DCMAKE_MAKE_PROGRAM=\"" + ninjaPathStr + "\"" +
        " -DCMAKE_RUNTIME_OUTPUT_DIRECTORY=\"" + outputDirStr + "\"" +
        " -DCMAKE_TRY_COMPILE_TARGET_TYPE=STATIC_LIBRARY" +
        " -DPLATFORM_WEB=1" +
        " -DEMSCRIPTEN_ROOT_PATH=\"" + EMSCRIPTEN_ROOT_PATH + "\"" +
        " -DPYTHON_EXECUTABLE=\"" + pythonPathStr + "\"" +
        " -DCMAKE_C_COMPILER=\"" + c_compilerPathStr + "\"" +
        " -DCMAKE_CXX_COMPILER=\"" + cxx_compilerPathStr + "\"" +
        cleanHostFlags + // <-- Новая агрессивная очистка
        " -DCMAKE_CXX_FLAGS=\"\"" + // <-- Очищаем C/CXX флаги от линкерных флагов
        " -DCMAKE_C_FLAGS=\"\"" +   // <-- Очищаем C/CXX флаги от линкерных флагов
        " -DCMAKE_EXE_LINKER_FLAGS=\"" + emLinkerFlags + "\"" +
        " -DCMAKE_BUILD_TYPE=Debug";
    if (!executeCommand(cmake_config_cmd, "Конфигурация CMake (Emscripten)")) {
        return false;
    }

    // 3. Сборка проекта
    std::string cmake_build_cmd = "cmake --build \"" + buildDirStr + "\"";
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