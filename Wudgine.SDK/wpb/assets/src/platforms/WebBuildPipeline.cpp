#include "include/api/PlatformBuildPipeline.hpp"
#include "include/platforms/WebBuildPipeline.hpp"

#include <map>

fs::path WUDGINE_SYSTEM_SHARED = "/Users/novaeiz/Wudafk/GameDev/Wudgine/system_shared";
fs::path WUDGINE_BUILD_SHARED = WUDGINE_SYSTEM_SHARED / "BuildSources";
fs::path EMSDK_ROOT_DIR = WUDGINE_BUILD_SHARED / "web/emsdk";

namespace {
    const std::string setup_emsdk_py = R"cmake(
import sys
import os
import subprocess
import requests
import zipfile
import shutil
from pathlib import Path
import stat # <-- ДОБАВЛЕНО: для работы с правами доступа

# URL для загрузки emsdk-portable
EMSDK_URL = "https://github.com/emscripten-core/emsdk/archive/refs/heads/main.zip"

def run_command(command, cwd):
    """Запускает команду в указанной директории."""
    print(f"      -> Выполнение: {' '.join(command)} в {cwd}")
    try:
        is_shell = sys.platform.startswith('win')
        result = subprocess.run(command, cwd=cwd, check=True, text=True, capture_output=True, shell=is_shell)
        print(result.stdout)
        if result.stderr:
            print(result.stderr)
        return True
    except subprocess.CalledProcessError as e:
        print(f"      ❌ ОШИБКА при выполнении команды:", file=sys.stderr)
        print(e.stdout, file=sys.stderr)
        print(e.stderr, file=sys.stderr)
        return False
    except FileNotFoundError:
        print(f"      ❌ ОШИБКА: Команда '{command[0]}' не найдена. Убедитесь, что она в PATH.", file=sys.stderr)
        return False


def main(install_dir_str):
    """Главная функция для установки Emscripten SDK."""
    install_dir = Path(install_dir_str).resolve()
    emsdk_repo_dir = install_dir / "emsdk-main"

    if (emsdk_repo_dir / "emsdk").exists() or (emsdk_repo_dir / "emsdk.bat").exists():
        #print(f"      ✅ Emscripten SDK уже существует в {emsdk_repo_dir}")
        print(emsdk_repo_dir)
        return 0

    print(f"      - Установка Emscripten SDK в директорию: {install_dir}")
    install_dir.mkdir(parents=True, exist_ok=True)
    zip_path = install_dir / "emsdk.zip"

    try:
        print(f"      - Скачивание Emsdk с {EMSDK_URL}...")
        with requests.get(EMSDK_URL, stream=True) as r:
            r.raise_for_status()
            with open(zip_path, 'wb') as f:
                for chunk in r.iter_content(chunk_size=8192):
                    f.write(chunk)
    except requests.exceptions.RequestException as e:
        print(f"      ❌ ОШИБКА: Не удалось скачать Emscripten SDK: {e}", file=sys.stderr)
        return 1

    print(f"      - Распаковка архива {zip_path}...")
    with zipfile.ZipFile(zip_path, 'r') as zip_ref:
        zip_ref.extractall(install_dir)
    zip_path.unlink()

    # --- НОВЫЙ БЛОК КОДА ДЛЯ ИСПРАВЛЕНИЯ ПРАВ ДОСТУПА ---
    # На macOS/Linux нужно явно дать права на исполнение.
    if not sys.platform.startswith('win'):
        emsdk_script_path = emsdk_repo_dir / "emsdk"
        if emsdk_script_path.exists():
            print(f"      - Установка прав на исполнение для {emsdk_script_path}...")
            # Получаем текущие права и добавляем право на исполнение для владельца (S_IXUSR)
            st = os.stat(emsdk_script_path)
            os.chmod(emsdk_script_path, st.st_mode | stat.S_IXUSR)
    # --- КОНЕЦ НОВОГО БЛОКА ---

    emsdk_script = "./emsdk.bat" if sys.platform.startswith('win') else "./emsdk"
    emcc_script = "../../../upstream/emscripten/emcc.bat" if sys.platform.startswith('win') else "../../../upstream/emscripten/emcc"

    if not run_command([emsdk_script, "install", "latest"], cwd=emsdk_repo_dir):
        return 1

    if not run_command([emsdk_script, "activate", "latest"], cwd=emsdk_repo_dir):
        return 1

    # 3. Генерация конфигурационного файла
    #if not run_command([emcc_script, "--generate-config"], cwd=emsdk_repo_dir):
    #    return 1

    print("\n      🎉 Emscripten SDK успешно установлен!")
    print(emsdk_repo_dir)


# --- ИНСТРУКЦИЯ ДЛЯ РЕШЕНИЯ ПРОБЛЕМЫ С CMAKE (ОБНОВЛЕНО) ---
    print("\n\n--- ВАЖНО ДЛЯ ИСПОЛЬЗОВАНИЯ С CMAKE (решение вашей ошибки) ---")
    print("Чтобы CMake правильно нашел компиляторы Emscripten (emcc/em++),")
    print("необходимо настроить переменные окружения и использовать скрипт-обертку 'emcmake' **при ручном запуске**.")
    print("\nЕсли вы вызываете CMake из собственного C++ скрипта (как в вашем случае):")
    print("Вам **не нужно** использовать 'emcmake', достаточно явного указания '-DCMAKE_TOOLCHAIN_FILE'.")
    print("\nДля ручного или скриптового запуска, не использующего ваш C++ код:")
    print(f"1. В терминале, откуда запускается ваш CMake-билд, выполните:")
    print(f"   source {emsdk_repo_dir}/emsdk_env.sh (для macOS/Linux) ИЛИ")
    print(f"   {emsdk_repo_dir}/emsdk_env.bat (для Windows)")
    print("2. Затем запустите CMake через 'emcmake':")
    print("   emcmake cmake <...ваши аргументы CMake...>")
    print("-----------------------------------------------------------------")


    sdk_path = "/Users/novaeiz/Wudafk/GameDev/Wudgine/Wudgine.Hub/.library/emsdk/emsdk-main"
    print(sdk_path)
    return 0

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Использование: python setup_emsdk.py <путь_для_установки>", file=sys.stderr)
        sys.exit(1)

    install_path = sys.argv[1]
    sys.exit(main(install_path))
)cmake";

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
}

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
fs::path getAndSetupEmscriptenSdkPath(const fs::path& projectPath, const fs::path& wpbRootPath, const fs::path& temp_scripts_dir) {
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
    fs::path python_script_path = temp_scripts_dir / "setup_emsdk.py";
    if (!fs::exists(python_script_path)) {
        std::cerr << "      ❌ ОШИБКА: Скрипт-установщик 'setup_emsdk.py' не найден." << std::endl;
        return "";
    }
    std::string command = "python3 \"" + python_script_path.string() + "\" \"" + EMSDK_ROOT_DIR.string() + "\"";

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

// ПЕРЕОПРЕДЕЛЯЕМ ВИРТУАЛЬНЫЙ МЕТОД
bool WebBuildPipeline::generateTemporaryFiles(const fs::path& projectPath, const fs::path& tempDir) {
    std::cout << "      📝 Генерация временных Python-скриптов для web..." << std::endl;

    if (!writeFile(tempDir / "setup_emsdk.py", setup_emsdk_py)) {
        return false;
        }

    std::cout << "      ✅ Временные скрипты для web успешно созданы." << std::endl;
    return true;
}

bool WebBuildPipeline::runCMakeAndCompile() {
    std::cout << "  [2/5] ⚔️  Компиляция проекта для платформы '" << platformName_ << "' (WebAssembly)..." << std::endl;

    fs::path wpbRootPath;
    // Добавьте логику для получения WPB_ROOT_PATH, если она необходима
    // if (::getWpbRootPath(wpbRootPath) != 0) { /*...*/ }

    fs::path emsdkPath = EMSDK_ROOT_DIR / "emsdk-main";
    // if (emsdkPath.empty()) {
    //     std::cerr << "      ❌ ОШИБКА: Не удалось найти или настроить Emscripten SDK." << std::endl;
    //     return false;
    // }
    auto buildType = "Debug";
    fs::path buildDir = projectPath_ / ".library/.build" / buildType / platformName_;
    // 💡 Директория для временных файлов
    fs::path build_temp_dir = projectPath_ / ".library/.build_temp";
    fs::path temp_scripts_dir = build_temp_dir/ platformName_ / "generated_cmake_scripts";

    // 1. Создаем "охранника"
    TemporaryDirectoryGuard tempGuard(build_temp_dir);
    if (!fs::create_directories(temp_scripts_dir)) {} // Игнорируем ошибку, если уже существует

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
    fs::path configFile = generateEmscriptenConfigFile(temp_scripts_dir, cmake_params);
    if (configFile.empty()) {
        return false;
    }

    // 1. ВЫЗЫВАЕМ УНИВЕРСАЛЬНЫЙ МЕТОД
    if (!generateTemporaryFiles(projectPath_, temp_scripts_dir)) {
        std::cerr << "      ❌ ОШИБКА: Не удалось сгенерировать временные скрипты Python." << std::endl;
        return false;
    }

    getAndSetupEmscriptenSdkPath(projectPath_, WPB_ROOT_PATH, temp_scripts_dir);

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