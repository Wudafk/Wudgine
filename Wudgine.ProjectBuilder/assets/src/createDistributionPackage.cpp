#include <iostream>
#include <string>
#include <filesystem>
#include <cstdlib> // Для std::system
#include <algorithm>
#include <stdexcept>
#include <system_error>

namespace fs = std::filesystem;

// Вспомогательная функция для запуска системной команды
bool execute_command(const std::string& command) {
    std::cout << "          -> Выполнение команды: " << command << std::endl;

    // std::system() возвращает 0 в случае успеха (или EXIT_SUCCESS).
    // На разных ОС код возврата может быть разным, но 0 - это универсальный успех.
    int result = std::system(command.c_str());

    if (result == 0) {
        return true;
    }

    // Обработка ошибок std::system() может быть сложной.
    // На POSIX systems, 0xFF00 (256 * exit_code) - распространенный случай.
    // Если результат != 0, считаем это ошибкой.
    std::cerr << "          ❌ Команда завершилась с ошибкой: код возврата " << result << std::endl;
    return false;
}

// Вспомогательная функция для кросс-платформенной нормализации пути для командной строки
std::string normalize_path_for_shell(const fs::path& p) {
    // 1. Преобразование в абсолютный путь для надежности.
    fs::path abs_path;
    try {
        abs_path = fs::absolute(p);
    } catch (const fs::filesystem_error& e) {
        // Если fs::absolute() терпит неудачу (например, путь не существует)
        std::cerr << "Предупреждение: Не удалось получить абсолютный путь для '" << p.string() << "': " << e.what() << ". Использование исходного пути." << std::endl;
        abs_path = p;
    }

    std::string path_str = abs_path.string();

    // 2. Замена обратных слешей на прямые.
    // Это помогает CMake и UNIX-подобным оболочкам (даже на Windows).
    std::replace(path_str.begin(), path_str.end(), '\\', '/');

    // 3. Заключение пути в кавычки.
    // Критически важно для путей с пробелами на любой ОС.
    // Необходимо экранировать кавычки, если они уже есть в пути (что маловероятно),
    // но для простоты просто заключаем в двойные кавычки.
    return "\"" + path_str + "\"";
}

bool createDistributionPackage(const fs::path& projectPath, const std::string& platform) {
    std::cout << "  [5/5] 📦  Создание финального дистрибутива..." << std::endl;
    // Директория для сборки CMake (build directory)
    fs::path cmakeBuildDir = projectPath / (".library/.build/" + platform);
    // Исходная директория для CMake (там, где лежит CMakeLists.txt)
    fs::path sourceDir = projectPath;

    // 💡 НОВАЯ ЦЕЛЕВАЯ ДИРЕКТОРИЯ ДЛЯ ИСПОЛНЯЕМЫХ ФАЙЛОВ
    fs::path outputDir = projectPath / "build" / platform;

    try {
        // 1. Создание директории для релиза и сборки
        std::cout << "      - Создание директорий: " << cmakeBuildDir.string() << " и " << outputDir.string() << std::endl;
        fs::create_directories(cmakeBuildDir);
        fs::create_directories(outputDir); // Создаем и целевую папку
    } catch (const fs::filesystem_error& e) {
        std::cerr << "      ❌ ОШИБКА: Не удалось создать директории: " << e.what() << std::endl;
        return false;
    }

    // --- Шаг 2: Конфигурация CMake ---
    std::cout << "      - ⚙️  Конфигурация CMake (используя абсолютные пути)..." << std::endl;

    // Получаем кросс-платформенно нормализованные пути в кавычках
    std::string normalizedSourcePath = normalize_path_for_shell(sourceDir);
    std::string normalizedBuildPath = normalize_path_for_shell(cmakeBuildDir);
    std::string normalizedOutputPath = normalize_path_for_shell(outputDir);

    // Команда конфигурации:
    // cmake -S <sourceDir> -B <buildDir> -DCMAKE_BUILD_TYPE=Release
    // std::string cmakeConfigCommand = "cmake -S " + normalizedSourcePath +
    std::string cmakeConfigCommand = "cmake -S " + normalizedSourcePath +
                                     " -B " + normalizedBuildPath +
                                     " -DCMAKE_BUILD_TYPE=Release" +
                                     " -DCMAKE_RUNTIME_OUTPUT_DIRECTORY=" + normalizedOutputPath +
                                     " -DPLATFORM=" + platform;

    std::cout << "cmakeConfigCommand = " << cmakeConfigCommand << std::endl;
    if (!execute_command(cmakeConfigCommand)) {
        std::cerr << "      ❌ ОШИБКА: Конфигурация CMake завершилась неудачей." << std::endl;
        return false;
    }

    // --- Шаг 3: Сборка CMake ---
    std::cout << "      - 🔨 Сборка проекта..." << std::endl;
    // Команда сборки:
    // cmake --build <buildDir> --config Release
    std::string cmakeBuildCommand = "cmake --build " + normalizedBuildPath +
                                    " --config Release"; // --config Release нужен на Visual Studio/Xcode генераторах

    if (!execute_command(cmakeBuildCommand)) {
        std::cerr << "      ❌ ОШИБКА: Сборка проекта CMake завершилась неудачей." << std::endl;
        return false;
    }

    // --- Шаг 4: Создание финального пакета (Архивация) ---
    // Здесь должна быть логика для архивации с использованием buildDir/release
    // ...

    std::string packageName = projectPath.filename().string() + "-" + platform;
    std::cout << "      ✅ Дистрибутив готов в папке '" << normalizedOutputPath << "' (собран в " << normalizedOutputPath << ")." << std::endl;
    return true;
}