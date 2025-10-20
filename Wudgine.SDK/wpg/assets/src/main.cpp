#include <iostream>
#include <string>
#include <filesystem>
#include <fstream>
#include <map>
#include <vector>

#include "generatingProjectFilesCpp/assets/include/systems/CameraSystem.hpp.cpp"
#include "generatingProjectFilesCpp/assets/include/systems/CircularMotionSystem.hpp.cpp"
#include "generatingProjectFilesCpp/assets/include/systems/SpinSystem.hpp.cpp"
#include "generatingProjectFilesCpp/assets/src/main.cpp.cpp"
#include "generatingProjectFilesCpp/assets/CMakeLists.txt.cpp"
#include "generatingProjectFilesCpp/CMakeLists.txt.cpp"
#include "generatingProjectFilesCpp/cmake/CMakeLists.txt.cpp"
#include "generatingProjectFilesCpp/cmake/environment.cmake.cpp"
#include "generatingProjectFilesCpp/cmake/includeDeps.cmake.cpp"
#include "generatingProjectFilesCpp/cmake/linkLibs.cmake.cpp"
#include "generatingProjectFilesCpp/cmake/mainEmpty.cpp.cpp"
#include "generatingProjectFilesCpp/cmake/methods.cmake.cpp"
#include "generatingProjectFilesCpp/cmake/output.cmake.cpp"
#include "generatingProjectFilesCpp/cmake/outputApply.cmake.cpp"
#include "generatingProjectFilesCpp/cmake/platform.cmake.cpp"
#include "generatingProjectFilesCpp/cmake/settings.cmake.cpp"
#include "generatingProjectFilesCpp/cmake/processSettings.cmake.cpp"
#include "generatingProjectFilesCpp/CMakePresets.json.cpp"
#include "generatingProjectFilesCpp/packages.json.cpp"
#include "generatingProjectFilesCpp/headless_packages.json.cpp"

#include "include/argsHelper.hpp"

namespace fs = std::filesystem;

fs::path G_CURRENT_PROJECT_ROOT;

const std::string LIBRARY_ROOT_DIR = ".library";



/**
 * @brief Берет "content" из map и записывает его в файл по пути "projectRelativeDirPath".
 * * @param file_data std::map<std::string, std::string> с ключами "projectRelativeDirPath" и "content".
 * @return true в случае успеха, false в случае ошибки (не найдены ключи, не удалось создать директории, не удалось открыть файл).
 */
bool writeContentToFile(const std::map<std::string, std::string>& file_data) {
    // 1. Извлечение пути и содержимого
    auto path_it = file_data.find("projectRelativeDirPath");
    auto content_it = file_data.find("content");

    if (path_it == file_data.end()) {
        std::cerr << "Ошибка: Ключ 'projectRelativeDirPath' не найден в map." << std::endl;
        return false;
    }

    if (content_it == file_data.end()) {
        std::cerr << "Ошибка: Ключ 'content' не найден в map." << std::endl;
        return false;
    }

    const std::string& relative_path_str = path_it->second;
    const std::string& content = content_it->second;

    // 2. Работа с путем (требуется C++17)
    std::filesystem::path file_path(G_CURRENT_PROJECT_ROOT.string() + "/" + relative_path_str);
    std::filesystem::path dir_path = file_path.parent_path();

    // 3. Создание директорий, если они не существуют
// 3. Создание директорий, если они не существуют (с повтором в случае конфликта)
    if (!dir_path.empty()) {
        const int MAX_ATTEMPTS = 2; // Повторить максимум один раз после удаления
        for (int attempt = 0; attempt < MAX_ATTEMPTS; ++attempt) {
            try {
                // 1. Попытка создать директории
                if (std::filesystem::create_directories(dir_path)) {
                    // Успешно создано (или уже существовало как директория)
                    break;
                }
                // Если create_directories вернула false, это не всегда ошибка,
                // но нам нужно полагаться на исключение для ошибки конфликта,
                // если мы не используем error_code.

            } catch (const std::filesystem::filesystem_error& e) {
                // 2. Ловим исключение

                // Проверяем, является ли ошибка конфликтом (например, "File exists" или "Not a directory")
                // Код ошибки std::errc::file_exists часто означает, что компонент пути - это файл.
                if (e.code() == std::errc::file_exists ||
                    (attempt == 0 && std::filesystem::exists(dir_path) && !std::filesystem::is_directory(dir_path)))
                {

                    // Конфликт: путь существует, но это не директория.
                    std::cerr << "Конфликт пути (Попытка " << attempt + 1 << "): " << dir_path.string()
                              << " существует, но не является директорией/была ошибка File Exists. ";

                    if (std::filesystem::is_regular_file(dir_path)) {
                        // Убеждаемся, что это обычный файл, который мы можем удалить
                        std::cerr << "Удаление конфликтующего файла..." << std::endl;

                        // 3. Попытка удаления
                        std::error_code ec_remove; // Используем error_code для удаления, чтобы избежать вложенных исключений
                        if (std::filesystem::remove(dir_path, ec_remove)) {
                            std::cerr << "Конфликтующий файл удален. Повторная попытка создания..." << std::endl;
                            // Цикл for перейдет к следующей попытке (attempt == 1)
                            continue;
                        } else {
                            std::cerr << "Критическая ошибка: Не удалось удалить файл (" << ec_remove.message() << "): " << dir_path.string() << std::endl;
                            return false;
                        }

                    } else {
                        // Это не обычный файл (например, директория с содержимым, символическая ссылка и т.п.),
                        // или мы не хотим его удалять.
                        std::cerr << "Ошибка: Путь " << dir_path.string() << " существует и не является директорией/обычным файлом. Отмена." << std::endl;
                        return false;
                    }
                } else {
                    // Это другое, неразрешимое исключение (например, "Permission denied")
                    std::cerr << "Ошибка файловой системы при создании директорий (" << e.code().message() << "): " << e.what() << std::endl;
                    return false;
                }
            } catch (const std::exception& e) {
                std::cerr << "Неизвестная ошибка при создании директорий: " << e.what() << std::endl;
                return false;
            }
        }

        // Проверка после цикла: если мы не вышли из цикла по break, значит, что-то пошло не так
        if (!std::filesystem::is_directory(dir_path)) {
            std::cerr << "Ошибка: Директория " << dir_path.string() << " не существует или не является директорией после всех попыток." << std::endl;
            return false;
        }
    }

    // 4. Запись содержимого в файл
    // std::ofstream - класс для записи в файл
    std::ofstream outfile(file_path, std::ios::out | std::ios::trunc); // Открываем для записи, очищая содержимое (trunc)

    if (!outfile.is_open()) {
        std::cerr << "Ошибка: Не удалось открыть файл для записи: " << file_path.string() << std::endl;
        return false;
    }

    // Записываем строку в файл
    outfile << content;

    // Проверка ошибок при записи
    if (outfile.fail()) {
        std::cerr << "Ошибка: Ошибка записи в файл: " << file_path.string() << std::endl;
        outfile.close();
        return false;
    }

    outfile.close();
    return true;
}


// Список всех файлов для генерации
const std::vector<std::map<std::string, std::string>> PROJECT_FILES_TO_GENERATE = {
    // CameraSystem_hpp,
    // CircularMotionSystem_hpp,
    // SpinSystem_hpp,
    // main_cpp,mainEmpty
    CMakeLists_txt,
    environment_cmake,
    includeDeps_cmake,
    linkLibs_cmake,
    mainEmpty_cpp,
    methods_cmake,
    output_cmake,
    outputApply_cmake,
    platform_cmake,
    processSettings_cmake,
    MainCMakeLists_txt, // Главный CMakeLists.txt
    CMakePresets_json
};

const std::map<std::string, std::map<std::string, std::string>> PROJECT_PACKAGES_BY_TYPE_TO_GENERATE = {
    {"default", packages_json},
    {"headless", headless_packages_json}
};

void replace_all(std::string& str, const std::string& from, const std::string& to) {
    if (from.empty())
        return;
    size_t start_pos = 0;
    while ((start_pos = str.find(from, start_pos)) != std::string::npos) {
        str.replace(start_pos, from.length(), to);
        // Перемещаем позицию для следующего поиска, чтобы избежать бесконечного цикла,
        // если `to` содержит `from` (например, замена "a" на "ba")
        start_pos += to.length();
    }
}

bool runCreateCommand(const std::string &projectName, const fs::path& projectPath, const std::string& projectType) {
    G_CURRENT_PROJECT_ROOT = projectPath / projectName;
    std::cout << "✨ === Запуск команды 'create' ===" << std::endl;
    std::cout << "Корневой каталог проекта: " << G_CURRENT_PROJECT_ROOT.string() << std::endl;

    bool all_success = true;

    // Итерируем по всем файлам для генерации
    for (const auto& file_data : PROJECT_FILES_TO_GENERATE) {
        if (!writeContentToFile(file_data)) {
            all_success = false;
            // Продолжаем, чтобы увидеть все ошибки, но можем и выйти: return false;
        }
    }

    for (const auto& file_data : PROJECT_PACKAGES_BY_TYPE_TO_GENERATE) {
        if (file_data.first == projectType) {
            if (!writeContentToFile(file_data.second)) {
                all_success = false;
                // Продолжаем, чтобы увидеть все ошибки, но можем и выйти: return false;
            }
            break;
        }
    }

    std::map<std::string, std::string> settings_cmake_instance = settings_cmake;
    auto settingsCmakeContent = settings_cmake_instance.at("content");
    replace_all(settingsCmakeContent,
        "set(ProjectName \"ProjectName\")",
        "set(ProjectName \""+projectName+"\")"
    );
    replace_all(settingsCmakeContent,
        "set(ProjectTarget \"ProjectName\")",
        "set(ProjectTarget \""+projectName+"\")"
    );
    settings_cmake_instance["content"] = settingsCmakeContent;

    if (!writeContentToFile(settings_cmake_instance)) {
        all_success = false;
        // Продолжаем, чтобы увидеть все ошибки, но можем и выйти: return false;
    }

    if (all_success) {
        std::cout << "\n✅ Проект успешно создан в: " << G_CURRENT_PROJECT_ROOT.string() << std::endl;
    } else {
        std::cout << "\n❌ ВНИМАНИЕ: Проект создан, но произошли ошибки при записи некоторых файлов." << std::endl;
    }

    return all_success;
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout << "--- Генератор Проектов Wudgine ---\n";
        std::cout << "Использование: wpg <команда> [аргументы]\n";
        std::cout << "Доступные команды:\n";
        std::cout << "  create [путь_к_проекту] [type(default|headless)] - Создает проект.\n";
        return 0;
    }

    // 1. Преобразуем char* argv[] в удобный std::vector<std::string>
    const std::vector<std::string> args(argv, argv + argc);

    std::string command = argv[1];
    std::transform(command.begin(), command.end(), command.begin(),
                    [](unsigned char c){ return std::tolower(c); });

    if (command == "create") {
        std::string projectType = "default";
        std::string editorVersion = "default";

        std::string projectName = argv[2];
        std::filesystem::path projectPath = fs::current_path();

        std::cout << "1 [CHECK]: projectPath.string() = " << projectPath.string() << std::endl;
        if (auto projectPathArg = getCmdOption(args, "--path")) {
            projectPath = projectPathArg.value();
        std::cout << "2 [CHECK]: projectPath.string() = " << projectPath.string() << std::endl;
        std::cout << "3 [CHECK]: projectPathArg.value()  = " << projectPathArg.value() << std::endl;
        }

        if (auto projectTypeArg = getCmdOption(args, "--type")) {
            projectType = projectTypeArg.value();
        }

        // Создаем корневой каталог .library, чтобы временный файл мог быть сохранен
        try {
            fs::create_directories(projectPath / projectName / LIBRARY_ROOT_DIR);
        } catch (const fs::filesystem_error& e) {
            std::cerr << "❌ ОШИБКА: Не удалось создать каталог " << LIBRARY_ROOT_DIR << ": " << e.what() << std::endl;
            return 1;
        }

        runCreateCommand(projectName, projectPath, projectType);
    } else {
        std::cerr << "❌ Ошибка: Неизвестная команда '" << command << "'.\n";
        return 1;
    }
    return 0;
}
