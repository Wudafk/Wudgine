#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <algorithm> // для std::transform
#include <sstream>   // для std::stringstream
#include <memory>    // для std::unique_ptr

// Предполагается, что вы создали эти файлы на основе предыдущего ответа
#include "include/api/PlatformBuildPipeline.hpp"
#include "include/platforms/LinuxBuildPipeline.hpp"
#include "include/platforms/MacOSBuildPipeline.hpp"
#include "include/platforms/WebBuildPipeline.hpp"
#include "include/platforms/WindowsBuildPipeline.hpp"
// #include "createDistributionPackage.cpp" // Если реализация находится в отдельном файле



// =====================================================================================
// Вспомогательные функции (Helper Functions)
// =====================================================================================

/**
 * @brief Выводит справку по использованию программы.
 */
void printHelp() {
    std::cout << "--- Сборщик Проектов Wudgine Builder ---\n";
    std::cout << "Использование: wpb --platform=<платформа1,платформа2,...> --project=<путь_к_проекту>\n\n";
    std::cout << "Аргументы:\n";
    std::cout << "  --platform      (обязательный) Целевая(ые) платформа(ы) для сборки.\n";
    std::cout << "                  Доступные значения: windows, macos, linux, android, ios.\n";
    std::cout << "                  Можно указать несколько через запятую (без пробелов).\n";
    std::cout << "                  Пример: --platform=windows,linux,android\n\n";
    std::cout << "  --project       (обязательный) Путь к корневому каталогу проекта.\n";
    std::cout << "                  Пример: --project=./MySuperGame\n";
}

/**
 * @brief Фабричная функция для создания нужного пайплайна.
 */
std::unique_ptr<PlatformBuildPipeline> createPipeline(
    const std::string& platform,
    const fs::path& projectPath)
{
    // Эта фабрика должна возвращать указатели на конкретные классы-реализации
    // (WindowsBuildPipeline, MacOSBuildPipeline, LinuxBuildPipeline и т.д.)
    if (platform == "windows") {
        return std::make_unique<WindowsBuildPipeline>(projectPath, platform);
    } else if (platform == "macos") {
        return std::make_unique<MacOSBuildPipeline>(projectPath, platform);
    } else if (platform == "linux") {
        return std::make_unique<LinuxBuildPipeline>(projectPath, platform);
    } else if (platform == "web") {
        return std::make_unique<WebBuildPipeline>(projectPath, platform);
    } else if (platform == "android") {
        // Пример заглушки для Android, если у вас нет полноценной реализации в .h
        class AndroidBuildPipeline : public PlatformBuildPipeline {
            using PlatformBuildPipeline::PlatformBuildPipeline;
            bool runProjectGeneration() override { std::cout << "  [1/5] ⚙️  Генерация проекта (Android)..." << std::endl; return true; }
            bool runCMakeAndCompile() override { std::cout << "  [2/5] ⚔️  Компиляция Android NDK/Java..." << std::endl; return true; }
            bool cookAssets() override { std::cout << "  [3/5] 🍳  Обработка ресурсов (Android)..." << std::endl; return true; }
            bool packageDependencies() override { std::cout << "  [4/5] 🔗  Упаковка JNI библиотек..." << std::endl; return true; }
            bool createDistributionPackage() override { std::cout << "  [5/5] 📦  Создание APK файла." << std::endl; return true; }
        };
        return std::make_unique<AndroidBuildPipeline>(projectPath, platform);
    } else if (platform == "ios") {
        // Пример заглушки для iOS, если у вас нет полноценной реализации в .h
        class IOSBuildPipeline : public PlatformBuildPipeline {
            using PlatformBuildPipeline::PlatformBuildPipeline;
            bool runProjectGeneration() override { std::cout << "  [1/5] ⚙️  Генерация проекта (iOS)..." << std::endl; return true; }
            bool runCMakeAndCompile() override { std::cout << "  [2/5] ⚔️  Компиляция iOS/Xcode..." << std::endl; return true; }
            bool cookAssets() override { std::cout << "  [3/5] 🍳  Обработка ресурсов (iOS)..." << std::endl; return true; }
            bool packageDependencies() override { std::cout << "  [4/5] 🔗  Упаковка .xcframework..." << std::endl; return true; }
            bool createDistributionPackage() override { std::cout << "  [5/5] 📦  Создание IPA файла." << std::endl; return true; }
        };
        return std::make_unique<IOSBuildPipeline>(projectPath, platform);
    }

    return nullptr; // Неизвестная платформа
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

    bool all_succeeded = true;

    for (const auto& platform : platforms) {
        std::unique_ptr<PlatformBuildPipeline> pipeline = createPipeline(platform, projectPath);

        if (!pipeline) {
            std::cerr << "❌ ОШИБКА: Неизвестная или неподдерживаемая платформа: '" << platform << "'. Пропуск." << std::endl;
            all_succeeded = false;
            continue;
        }

        if (!pipeline->runPipeline()) {
            all_succeeded = false;
        }
    }

    if (all_succeeded) {
        std::cout << "✅✅✅ Wudgine Builder успешно завершил все задачи. ✅✅✅" << std::endl;
    } else {
        std::cout << "🛑🛑🛑 Wudgine Builder завершен с ошибками на некоторых платформах. 🛑🛑🛑" << std::endl;
    }
}


// =====================================================================================
// Основная логика (main)
// =====================================================================================

int main(int argc, char* argv[]) {
    // Проверка минимального количества аргументов: wpb --platform=... --project=...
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

    // Проверка, что путь к проекту существует и является директорией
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