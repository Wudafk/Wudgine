#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <algorithm> // для std::transform
#include <sstream>   // для std::stringstream

#include "createDistributionPackage.cpp"

namespace fs = std::filesystem;

// =====================================================================================
// Вспомогательные функции-заглушки для демонстрации процесса сборки
// В реальном проекте здесь будет вызов внешних утилит, компиляторов и т.д.
// =====================================================================================

/**
 * @brief Имитирует запуск генератора проектов (wpg) для обновления сборочных файлов.
 * @param projectPath Путь к корню проекта.
 * @return true в случае успеха.
 */
bool runProjectGeneration(const fs::path& projectPath) {
    std::cout << "  [1/5] ⚙️  Запуск генератора проектов для обновления CMakeLists.txt..." << std::endl;
    // В реальной реализации здесь был бы вызов:
    // system("wpg create " + projectPath.string());
    std::cout << "      ✅ Файлы проекта успешно сгенерированы/обновлены." << std::endl;
    return true;
}

/**
 * @brief Имитирует вызов CMake и системы сборки (Ninja/Make) для компиляции проекта.
 * @param projectPath Путь к корню проекта.
 * @param platform Целевая платформа ("windows", "macos", "linux").
 * @return true в случае успеха.
 */
bool runCMakeAndCompile(const fs::path& projectPath, const std::string& platform) {
    std::cout << "  [2/5] ⚔️  Компиляция проекта для платформы '" << platform << "'..." << std::endl;
    // fs::path buildDir = projectPath / "build" / platform;
    //
    // // Создаем директорию для сборки
    // try {
    //     fs::create_directories(buildDir);
    // } catch (const fs::filesystem_error& e) {
    //     std::cerr << "      ❌ ОШИБКА: Не удалось создать директорию сборки: " << e.what() << std::endl;
    //     return false;
    // }

    if (platform == "windows") {
        std::cout << "      - Настройка CMake с тулчейном MinGW для Windows..." << std::endl;
        // system("cmake -S . -B build/windows -G Ninja -DCMAKE_TOOLCHAIN_FILE=...");
        std::cout << "      - Запуск компиляции с помощью Ninja..." << std::endl;
        // system("cmake --build build/windows");
    } else if (platform == "macos") {
        std::cout << "      - Настройка CMake с тулчейном Clang для macOS..." << std::endl;
        std::cout << "      - Запуск компиляции с помощью Ninja..." << std::endl;
    } else if (platform == "linux") {
        std::cout << "      - Настройка CMake с тулчейном GCC для Linux..." << std::endl;
        std::cout << "      - Запуск компиляции с помощью Ninja..." << std::endl;
    } else {
        std::cerr << "      ❌ ОШИБКА: Неизвестная платформа для компиляции: " << platform << std::endl;
        return false;
    }

    std::cout << "      ✅ Проект успешно скомпилирован." << std::endl;
    return true;
}

/**
 * @brief Имитирует процесс "готовки" ассетов: конвертация, сжатие, упаковка.
 * @param projectPath Путь к корню проекта.
 * @param platform Целевая платформа.
 * @return true в случае успеха.
 */
bool cookAssets(const fs::path& projectPath, const std::string& platform) {
    std::cout << "  [3/5] 🍳  Обработка и упаковка ресурсов ('Cooking')..." << std::endl;
    std::cout << "      - Конвертация текстур в сжатые форматы (.dds)..." << std::endl;
    std::cout << "      - Компиляция шейдеров под целевой рендер..." << std::endl;
    std::cout << "      - Упаковка всех ассетов в единый файл 'data.pak'..." << std::endl;
    std::cout << "      ✅ Ресурсы готовы." << std::endl;
    return true;
}

/**
 * @brief Имитирует поиск и копирование необходимых динамических библиотек.
 * @param projectPath Путь к корню проекта.
 * @param platform Целевая платформа.
 * @return true в случае успеха.
 */
bool packageDependencies(const fs::path& projectPath, const std::string& platform) {
    std::cout << "  [4/5] 🔗  Управление зависимостями для дистрибуции..." << std::endl;

    if (platform == "windows") {
        std::cout << "      - Поиск и копирование необходимых .dll файлов в папку с .exe..." << std::endl;
    } else if (platform == "macos") {
        std::cout << "      - Встраивание .dylib библиотек внутрь .app бандла..." << std::endl;
    } else if (platform == "linux") {
        std::cout << "      - Подготовка скрипта для проверки наличия .so библиотек..." << std::endl;
    }

    std::cout << "      ✅ Зависимости обработаны." << std::endl;
    return true;
}

/**
 * @brief Имитирует создание финального дистрибутива (архива, инсталлятора).
 * @param projectPath Путь к корню проекта.
 * @param platform Целевая платформа.
 * @return true в случае успеха.
 */
// bool createDistributionPackage(const fs::path& projectPath, const std::string& platform) {
//     std::cout << "  [5/5] 📦  Создание финального дистрибутива..." << std::endl;
//     fs::path releaseDir = projectPath / "release";
//
//     try {
//         fs::create_directories(releaseDir);
//     } catch (const fs::filesystem_error& e) {
//         std::cerr << "      ❌ ОШИБКА: Не удалось создать директорию 'release': " << e.what() << std::endl;
//         return false;
//     }
//
//     std::string packageName = projectPath.filename().string() + "-" + platform;
//
//     if (platform == "windows") {
//         std::cout << "      - Создание " << packageName << ".zip архива..." << std::endl;
//     } else if (platform == "macos") {
//         std::cout << "      - Создание " << packageName << ".dmg образа диска..." << std::endl;
//     } else if (platform == "linux") {
//         std::cout << "      - Создание " << packageName << ".tar.gz архива..." << std::endl;
//     }
//
//     std::cout << "      ✅ Дистрибутив готов в папке '" << releaseDir.string() << "'." << std::endl;
//     return true;
// }


// =====================================================================================
// Основная логика CLI
// =====================================================================================

/**
 * @brief Выводит справку по использованию программы.
 */
void printHelp() {
    std::cout << "--- Сборщик Проектов Wudgine Builder ---\n";
    std::cout << "Использование: wpb --platform=<платформа1,платформа2,...> --project=<путь_к_проекту>\n\n";
    std::cout << "Аргументы:\n";
    std::cout << "  --platform      (обязательный) Целевая(ые) платформа(ы) для сборки.\n";
    std::cout << "                  Доступные значения: windows, macos, linux.\n";
    std::cout << "                  Можно указать несколько через запятую (без пробелов).\n";
    std::cout << "                  Пример: --platform=windows,linux\n\n";
    std::cout << "  --project       (обязательный) Путь к корневому каталогу проекта.\n";
    std::cout << "                  Пример: --project=./MySuperGame\n";
}

/**
 * @brief Главная функция, запускающая весь процесс сборки для указанных платформ.
 * @param projectPath Путь к проекту.
 * @param platforms Вектор с названиями целевых платформ.
 */
void runBuildCommand(const fs::path& projectPath, const std::vector<std::string>& platforms) {
    std::cout << "=== 🏗️  Запуск Wudgine Builder ===\n";
    std::cout << "Проект для сборки: " << projectPath.string() << "\n";
    std::cout << "Целевые платформы: ";
    for (size_t i = 0; i < platforms.size(); ++i) {
        std::cout << platforms[i] << (i == platforms.size() - 1 ? "" : ", ");
    }
    std::cout << "\n" << std::endl;

    for (const auto& platform : platforms) {
        std::cout << "--- Начало сборки для платформы '" << platform << "' ---" << std::endl;

        if (!runProjectGeneration(projectPath) ||
            !runCMakeAndCompile(projectPath, platform) ||
            !cookAssets(projectPath, platform) ||
            !packageDependencies(projectPath, platform) ||
            !createDistributionPackage(projectPath, platform))
        {
            std::cerr << "\n❌ КРИТИЧЕСКАЯ ОШИБКА: Сборка для платформы '" << platform << "' провалена. Прерывание." << std::endl;
            // Можно либо прервать весь процесс, либо продолжить для других платформ.
            // Здесь мы прерываем.
            return;
        }

        std::cout << "--- 🎉 Успешное завершение сборки для '" << platform << "' ---\n" << std::endl;
    }

    std::cout << "✅✅✅ Wudgine Builder успешно завершил все задачи. ✅✅✅" << std::endl;
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printHelp();
        return 1;
    }

    std::string projectPathStr;
    std::vector<std::string> platforms;

    // 1. Парсинг аргументов командной строки
    const std::string platformPrefix = "--platform=";
    const std::string projectPrefix = "--project=";

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg.rfind(platformPrefix, 0) == 0) {
            std::string platformList = arg.substr(platformPrefix.length());
            std::stringstream ss(platformList);
            std::string platform;
            while (std::getline(ss, platform, ',')) {
                // Приводим к нижнему регистру для унификации
                std::transform(platform.begin(), platform.end(), platform.begin(),
                    [](unsigned char c){ return std::tolower(c); });
                platforms.push_back(platform);
            }
        } else if (arg.rfind(projectPrefix, 0) == 0) {
            projectPathStr = arg.substr(projectPrefix.length());
        } else {
            std::cerr << "❌ ОШИБКА: Неизвестный аргумент '" << arg << "'.\n" << std::endl;
            printHelp();
            return 1;
        }
    }

    // 2. Валидация аргументов
    if (platforms.empty()) {
        std::cerr << "❌ ОШИБКА: Аргумент --platform не указан или пуст.\n" << std::endl;
        printHelp();
        return 1;
    }

    if (projectPathStr.empty()) {
        std::cerr << "❌ ОШИБКА: Аргумент --project не указан.\n" << std::endl;
        printHelp();
        return 1;
    }

    fs::path projectPath(projectPathStr);
    std::error_code ec;
    if (!fs::is_directory(projectPath, ec)) {
        std::cerr << "❌ ОШИБКА: Указанный путь проекта не существует или не является каталогом: " << projectPath.string() << "\n";
        if (ec) {
             std::cerr << "   (Системная ошибка: " << ec.message() << ")\n";
        }
        return 1;
    }

    // Делаем путь абсолютным для надежности
    projectPath = fs::absolute(projectPath);

    // 3. Запуск основной логики
    runBuildCommand(projectPath, platforms);

    return 0;
}