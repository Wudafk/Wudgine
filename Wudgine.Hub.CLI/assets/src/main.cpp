// src/main.cpp
#include "include/Commands.hpp"
#include "include/argsHelper.hpp"
#include "include/HubManager.hpp" // Нужен для доступа к HUB_ROOT_DIR
#include <iostream>
#include <vector>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;

// Вспомогательные функции, относящиеся к CLI
std::string toLower(std::string str) {
    std::transform(str.begin(), str.end(), str.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    return str;
}

/**
 * @brief Выводит справку по использованию программы Wudgine Hub CLI.
 */
void printHelp() {
    std::cout << "--- Wudgine Hub CLI ---\n";
    std::cout << "Инструмент для управления версиями движка, проектами и их сборками.\n\n";

    std::cout << "Использование:\n";
    std::cout << "  whub <команда> [аргументы] [опции]\n\n";
    std::cout << "  whub help\n\n";

    std::cout << "Доступные команды:\n";
    std::cout << "  editors (list-editors)   Список установленных версий движка.\n";
    std::cout << "  projects (list-projects) Список зарегистрированных проектов.\n";
    std::cout << "  install <версия>         Установить указанную версию движка.\n";
    std::cout << "                           Пример: whub install 1.0.0-beta\n";
    std::cout << "  new (create) <имя>       Создать новый проект.\n";
    std::cout << "                           Опции: --path=<путь> (по умолчанию: текущий каталог)\n";
    std::cout << "                           Пример: whub new MyGame --path=~/Projects\n";
    std::cout << "  build                    Собрать проект.\n";
    std::cout << "                           (На данный момент не реализовано в main, но должно быть добавлено)\n";
    std::cout << "                           Опции: --project=<путь> (обязательно), --platform=<платформа1,...> (обязательно)\n";
    std::cout << "                           Пример: whub build --project=./MyGame --platform=windows,linux\n";
    std::cout << "  help                     Вывести эту справку.\n\n";

    std::cout << "Для получения справки по конкретной команде (если она будет реализована):\n";
    std::cout << "  whub help <команда>\n";
}

int main(int argc, char* argv[]) {
    try {
        // Инициализация. Используем публичный доступ к путям через HubManager, если нужно
        // Или передаем пути в конструктор HubManager'а.
        // Для простоты оставим как есть, но в идеале HubManager должен сам себя инициализировать.
        fs::create_directories(fs::path(getenv("HOME")) / ".wudgine/hub");
        fs::create_directories(fs::path(getenv("HOME")) / ".wudgine/hub" / "editors");
    } catch (const fs::filesystem_error& e) {
        std::cerr << "❌ FATAL: Could not create required directories: " << e.what() << std::endl;
        return 1;
    }

    if (argc < 2) {
        printHelp();
        return 0;
    }

    const std::vector<std::string> args(argv, argv + argc);
    std::string command = toLower(args[1]);

    if (command == "editors" || command == "list-editors") {
        Commands::runListEditorsCommand();
    } else if (command == "projects" || command == "list-projects") {
        Commands::runListProjectsCommand();
    } else if (command == "install") {
        if (args.size() < 3) {
            std::cerr << "❌ Error: The 'install' command requires a version string." << std::endl;
            return 1;
        }
        Commands::runInstallCommand(args[2]);
    } else if (command == "new" || command == "create") {
        if (args.size() < 3) {
            std::cerr << "❌ Error: The 'new' command requires a project name." << std::endl;
            return 1;
        }
        auto projectFolderPath = fs::current_path();
        if (auto projectFolderPathArg = getCmdOption(args, "--path")) {
            projectFolderPath = projectFolderPathArg.value();
        }
        Commands::runNewProjectCommand(projectFolderPath, args[2]);
    } else if (command == "build") {
        if (!getCmdOption(args, "--project") || !getCmdOption(args, "--platform")) {
            std::cerr << "❌ Error: The 'build' command requires both --project and --platform options." << std::endl;
            // В идеале, здесь нужно вызвать Commands::runBuildHelp();
            return 1;
        }
        auto projectPath = getCmdOption(args, "--project").value();
        auto platformsStr = getCmdOption(args, "--platform").value();
        // Commands::runBuildCommand(projectPath, platformsStr); // Вызов вашей функции сборки
        std::cout << "✅ Building project: " << projectPath << " for platforms: " << platformsStr << std::endl;
    } else if (command == "help") {
        printHelp();
    } else {
        std::cerr << "❌ Error: Unknown command '" << args[1] << "'.\n";
        printHelp();
        return 1;
    }

    return 0;
}