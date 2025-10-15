#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <sstream>
#include <cstdio>
#include <set>

#include <unistd.h> // Для sleep, если хотите

#include "nlohmann/json.hpp"
#include "Version.h"

using json = nlohmann::json;
namespace fs = std::filesystem;

// --- 1. ОПРЕДЕЛЕНИЯ ТИПОВ И КОНСТАНТ ---

enum class InstallStrategy {
    UNKNOWN,
    GIT_URL_EXPLICIT,
    LOCAL_PATH,
    CUSTOM_SCRIPT
};

enum class CMakeIntegrationType {
    SUBDIRECTORY,
    INCLUDE
};

struct PackageInfo {
    std::string name;
    std::string version;
    std::string url;
    InstallStrategy strategy = InstallStrategy::UNKNOWN;
    bool requiresScripts = false;
    bool isConventionGenerated = false;
    std::map<std::string, std::string> internalDependencies;
    std::vector<std::string> linkLibraries;
    CMakeIntegrationType cmakeIntegration = CMakeIntegrationType::SUBDIRECTORY;
    PackageInfo() = default;
};


// Глобальная переменная для хранения PID фонового процесса sudo-таймера
pid_t SUDO_TIMER_PID = -1;
// Используем pid_t из <sys/types.h>, которую, возможно, нужно включить.
// Для простоты, пока будем использовать int и помнить, что это PID.

const std::string BASE_SCRIPT_REPO_URL = "https://github.com/wudgine-packages/";
using Dependencies = std::map<std::string, PackageInfo>;

fs::path PROJECT_ROOT_DIR = fs::current_path();
const std::string LIBRARY_ROOT_DIR = ".library";
const std::string LIBRARY_CMAKE_ROOT_DIR = LIBRARY_ROOT_DIR + "/.cmake";
const std::string LIBRARY_CMAKE_DEPS_FOLDER_NAME = "deps";
const std::string DEPS_ROOT_DIR = LIBRARY_CMAKE_ROOT_DIR + "/" + LIBRARY_CMAKE_DEPS_FOLDER_NAME;
const std::string TMP_SCRIPTS_DIR = LIBRARY_ROOT_DIR + "/.tmp_pkg_scripts";
const std::string PACKAGE_MANIFEST_FILE = "package.json";
const std::string CMAKE_DEPS_INCLUDE_FILE = "includeDeps.cmake";
const std::string CMAKE_LIBS_INCLUDE_FILE = "linkLibs.cmake";

// <<< ИЗМЕНЕНИЕ: Список путей к локальным репозиториям пакетов. >>>
// ЗАМЕНИТЕ ЭТИ ПУТИ НА ВАШИ РЕАЛЬНЫЕ ПУТИ!
const std::vector<fs::path> LOCAL_PACKAGE_REPOSITORIES = {
    "/Users/novaeiz/Wudafk/GameDev/Wudgine/Wudgine.Packages",
    "/Users/novaeiz/Wudafk/GameDev/Wudgine/Wudgine.Packages.third_party",
    // "/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/src",
    // "/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/modules/Wudgine/modules"
    // Пример для Windows: "C:/Users/YourUser/Documents/WudginePackages"
};

//==

// НОВЫЕ ФУНКЦИИ ДЛЯ УПРАВЛЕНИЯ SUDO



bool startSudoTimer() {
    std::cout << "\n--- Запрос прав администратора ---" << std::endl;
    std::cout << "Введите пароль. Таймаут sudo будет автоматически продлен." << std::endl;

    // 1. Запрос пароля (Блокирующий, но необходимый шаг)
    if (std::system("sudo -v") != 0) {
        std::cerr << "❌ Ошибка: Не удалось получить права sudo." << std::endl;
        return false;
    }

    // --- КРИТИЧЕСКОЕ ИЗМЕНЕНИЕ: Запуск через nohup для надежного фона ---

    // 2. Команда для запуска фонового цикла (без первого sleep)
    // Цикл: (sudo -n true -> sleep 60 -> sudo -n true -> ...)
    // & переводит его в фон.
    // nohup гарантирует, что он будет работать даже после завершения родительской оболочки C++.
    std::string loop_script = R"(
        while true; do sudo -n true; sleep 60; done
    )";

    // Запускаем скрипт, чтобы его PID был получен.
    // Используем bash -c '...' & для немедленного возврата управления.
    // > /dev/null 2>&1 перенаправляет весь вывод, чтобы не засорять терминал.
    std::string full_command = "nohup bash -c '" + loop_script + "' > /dev/null 2>&1 &";

    // 3. Запуск команды в фоне и получение PID последнего фонового процесса
    // Мы запускаем команду для получения PID ОТДЕЛЬНО, сразу после nohup.
    // Это не гарантирует получение PID именно запущенного nohup процесса,
    // но это максимально близкое решение без использования fork/exec.
    // Для macOS/Linux, PID последнего процесса (nohup) будет в $!.

    // ВНИМАНИЕ: std::system("... &") делает получение PID ненадежным.
    // Мы вернемся к старому методу с PID-файлом, но упростим его.

    std::string pid_capture_command = R"(
        # Запускаем цикл в фоне и сразу записываем его PID
        ( while true; do sudo -n true; sleep 60; done ) &
        echo $! > /tmp/wpn_sudo_timer.pid
    )";

    // Используем `bash -c '... &'` для гарантированного фона,
    // но полагаемся на то, что теперь, когда вы устранили проблему с `curl`,
    // этот механизм будет работать надежнее.
    std::system(("bash -c '" + pid_capture_command + "'").c_str());

    // 3. Синхронизация: Ждем 0.1 секунды.
    usleep(100000);

    // 4. Считываем PID из временного файла (остается без изменений)
    std::ifstream pid_file("/tmp/wpn_sudo_timer.pid");
    std::string pid_str;
    if (pid_file >> pid_str) {
        try {
            SUDO_TIMER_PID = std::stoi(pid_str);
            // std::cout << "🔄 Продление прав sudo начато (PID: " << SUDO_TIMER_PID << ")." << std::endl;
        } catch (const std::exception& e) {
            std::cerr << "❌ Ошибка: Не удалось преобразовать PID в число." << std::endl;
            SUDO_TIMER_PID = -1;
            return false;
        }
    } else {
        std::cerr << "❌ Ошибка: Не удалось прочитать PID из файла. Файл пуст или отсутствует. Процесс может блокироваться." << std::endl;
        SUDO_TIMER_PID = -1;

        // Дополнительная проверка: Если файл не прочитан, попробуем завершить
        // все фоновые процессы на случай, если они все же запустились.
        std::system("sudo pkill -f 'sudo -n true' > /dev/null 2>&1");
        return false;
    }

    // 5. Удаляем временный файл
    std::remove("/tmp/wpn_sudo_timer.pid");
    return true;
}

void stopSudoTimer() {
    if (SUDO_TIMER_PID != -1) {
        // std::cout << "\n--- Остановка таймера sudo ---" << std::endl;
        // Используем sudo kill для завершения процесса
        std::string kill_cmd = "sudo kill " + std::to_string(SUDO_TIMER_PID);
        if (std::system(kill_cmd.c_str()) == 0) {
            // std::cout << "✅ Таймер sudo (PID: " << SUDO_TIMER_PID << ") остановлен." << std::endl;
        } else {
            std::cerr << "⚠️ ВНИМАНИЕ: Не удалось остановить таймер sudo (PID: " << SUDO_TIMER_PID << "). Возможно, он уже завершен или требуется pkill." << std::endl;
            // Дополнительная попытка на случай, если PID изменился или неверный
            std::system("sudo pkill -f 'sudo -n true' > /dev/null 2>&1");
        }
        SUDO_TIMER_PID = -1;
    }
}

// --- 2. ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ---



bool executeCommand(const std::string& command) {
    // Вывод команды для отладки
    std::cout << "\n-> Выполнение: " << command << std::endl;

    // std::system() возвращает статус завершения, который нужно проверить.
    int exit_code = std::system(command.c_str());

    // Проверяем код завершения.
    // Код 0 означает успех. Любое другое значение - ошибка.
    if (exit_code != 0) {
        // --- КРИТИЧЕСКОЕ ИЗМЕНЕНИЕ ---
        // Выбрасываем исключение, которое будет перехвачено в runInstallCommand.
        std::string error_msg = "Команда завершилась с ошибкой! Код: " + std::to_string(exit_code) + "\nКоманда: " + command;
        throw std::runtime_error(error_msg);
        // -----------------------------
        return false; // Не будет достигнуто, но оставлено для наглядности
    }

    std::cout << "-> ✅ Успех." << std::endl;
    return true;
}

// <<< ИЗМЕНЕНИЕ: readPackageInfoFromManifest теперь возвращает пару {имя, версия} >>>
std::pair<std::string, std::string> readPackageInfoFromManifest(const fs::path& manifestPath) {
    if (!fs::exists(manifestPath)) return {"", ""};
    try {
        std::ifstream file(manifestPath);
        if (!file.is_open() || file.peek() == std::ifstream::traits_type::eof()) return {"", ""};

        json data = json::parse(file);
        if (data.contains("name") && data["name"].is_string() &&
            data.contains("version") && data["version"].is_string()) {
            return {data["name"].get<std::string>(), data["version"].get<std::string>()};
            }
    } catch (const json::exception& e) {
        std::cerr << "  -> ⚠️ ВНИМАНИЕ: Ошибка парсинга " << manifestPath.string() << ": " << e.what() << std::endl;
    }
    return {"", ""};
}



// <<< ИЗМЕНЕНИЕ: findPackageInLocalRepositories теперь ищет ЛУЧШУЮ подходящую версию >>>
fs::path findPackageInLocalRepositories(const std::string& name, const std::string& versionRequirementStr) {
    std::cout << "  -> [CACHE] Поиск локального пакета " << name << " (требование: " << versionRequirementStr << ")..." << std::endl;
    VersionRequirement requirement(versionRequirementStr);

    fs::path bestMatchPath;
    Version bestMatchVersion("0.0.0"); // Начинаем с самой низкой версии
    bool matchFound = false;

    for (const auto& repoPath : LOCAL_PACKAGE_REPOSITORIES) {
        if (!fs::exists(repoPath) || !fs::is_directory(repoPath)) continue;

        for (const auto& entry : fs::recursive_directory_iterator(repoPath, fs::directory_options::skip_permission_denied)) {
            if (entry.is_regular_file() && entry.path().filename() == PACKAGE_MANIFEST_FILE) {
                auto [localName, localVersionStr] = readPackageInfoFromManifest(entry.path());

                if (localName == name) {
                    Version localVersion(localVersionStr);
                    if (requirement.isSatisfiedBy(localVersion)) {
                        // Если "auto", то первая же подходящая версия - лучшая.
                        if (versionRequirementStr == "auto" || versionRequirementStr == "*" || versionRequirementStr == "latest") {
                             std::cout << "  -> [CACHE] ✅ Найден 'auto' пакет: " << entry.path().parent_path().string() << " (" << localVersion.toString() << ")" << std::endl;
                             return entry.path().parent_path();
                        }

                        // Иначе ищем самую последнюю версию, удовлетворяющую условию
                        if (localVersion > bestMatchVersion) {
                            bestMatchVersion = localVersion;
                            bestMatchPath = entry.path().parent_path();
                            matchFound = true;
                        }
                    }
                }
            }
        }
    }

    if (matchFound) {
        std::cout << "  -> [CACHE] ✅ Найдена лучшая версия: " << bestMatchVersion.toString() << " в " << bestMatchPath.string() << std::endl;
        return bestMatchPath;
    }

    std::cout << "  -> [CACHE] ℹ️  Подходящая локальная копия не найдена. Будет произведена загрузка из сети." << std::endl;
    return {};
}

bool checkLocalPackageForScripts(const fs::path& packagePath) {
    fs::path manifestPath = packagePath / PACKAGE_MANIFEST_FILE;
    if (!fs::exists(manifestPath)) return false;
    try {
        std::ifstream file(manifestPath);
        if (!file.is_open() || file.peek() == std::ifstream::traits_type::eof()) return false;
        json data = json::parse(file);
        if (data.contains("has_install_scripts") && data["has_install_scripts"].is_boolean()) {
            return data["has_install_scripts"].get<bool>();
        }
        if (data.contains("is_installer") && data["is_installer"].is_boolean()) {
            return data["is_installer"].get<bool>();
        }
    } catch (const json::exception& e) {
        std::cerr << "  -> ⚠️ ВНИМАНИЕ: Ошибка парсинга package.json в " << packagePath.string() << ": " << e.what() << std::endl;
    }
    return false;
}

bool fetchAndCheckRemoteManifest(const PackageInfo& info) {
    std::string rawUrl = info.url;
    if (rawUrl.size() > 4 && rawUrl.substr(rawUrl.size() - 4) == ".git") {
        rawUrl.resize(rawUrl.size() - 4);
    }
    size_t ghPos = rawUrl.find("github.com");
    if (ghPos != std::string::npos) {
        rawUrl.replace(ghPos, 10, "raw.githubusercontent.com");
    }
    rawUrl += "/main/" + PACKAGE_MANIFEST_FILE;
    std::cout << "  -> [CHECK] Проверка удаленного манифеста: " << rawUrl << std::endl;
    fs::path tempFile = PROJECT_ROOT_DIR / LIBRARY_ROOT_DIR / "temp_remote_manifest.json";
    std::string curlCmd = "curl -sS -L -f \"" + rawUrl + "\" -o \"" + tempFile.string() + "\"";

    if (!executeCommand(curlCmd)) {
        if (fs::exists(tempFile)) fs::remove(tempFile);
        return false;
    }

    bool hasScripts = false;
    try {
        std::ifstream file(tempFile);
        if (file.is_open() && file.peek() != std::ifstream::traits_type::eof()) {
            json data = json::parse(file);
            if (data.contains("has_install_scripts") && data["has_install_scripts"].is_boolean()) {
                hasScripts = data["has_install_scripts"].get<bool>();
            }
            if (!hasScripts && data.contains("is_installer") && data["is_installer"].is_boolean()) {
                 hasScripts = data["is_installer"].get<bool>();
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "  -> [CHECK] ⚠️ Ошибка при чтении/парсинге: " << e.what() << ". Предполагаем, что скриптов нет." << std::endl;
    }

    if (fs::exists(tempFile)) fs::remove(tempFile);
    return hasScripts;
}

void readManifestData(const fs::path& packagePath, PackageInfo& info, const fs::path& basePath) {
    fs::path manifestPath = packagePath / PACKAGE_MANIFEST_FILE;
    if (!fs::exists(manifestPath)) return;

    try {
        std::ifstream file(manifestPath);
        if (!file.is_open() || file.peek() == std::ifstream::traits_type::eof()) return;

        json data = json::parse(file);

        if (data.contains("dependencies") && data["dependencies"].is_object()) {
            for (auto& [depName, depValue] : data["dependencies"].items()) {
                if (depValue.is_string()) {
                    std::string valueStr = depValue.get<std::string>();
                    if (valueStr.rfind("file:", 0) == 0) {
                        fs::path relativePath = valueStr.substr(5);
                        fs::path absolutePath = fs::canonical(basePath / relativePath);
                        info.internalDependencies[depName] = "file:" + absolutePath.string();
                    } else {
                        info.internalDependencies[depName] = valueStr;
                    }
                }
            }
        }

        if (data.contains("link_libraries") && data["link_libraries"].is_array()) {
            for (const auto& lib : data["link_libraries"]) {
                if (lib.is_string()) {
                    info.linkLibraries.push_back(lib.get<std::string>());
                }
            }
        }

    } catch (const std::exception& e) {
        std::cerr << "  -> ⚠️ ВНИМАНИЕ: Не удалось прочитать данные из " << manifestPath.string() << ": " << e.what() << std::endl;
    }
}

std::vector<std::string> topologicalSort(const Dependencies& dependencies) {
    std::map<std::string, std::set<std::string>> adj;
    std::map<std::string, int> in_degree;

    for (const auto& [name, info] : dependencies) {
        in_degree[name] = 0;
        adj[name] = {};
    }

    for (const auto& [name, info] : dependencies) {
        for (const auto& [depName, _] : info.internalDependencies) {
            if (dependencies.count(depName)) {
                adj[depName].insert(name);
                in_degree[name]++;
            } else {
                 std::cout << "  -> ⚠️ ВНИМАНИЕ: Зависимость '" << depName << "' для пакета '" << name << "' не была установлена. Игнорируется в CMake." << std::endl;
            }
        }
    }

    std::vector<std::string> queue;
    for (const auto& [name, degree] : in_degree) {
        if (degree == 0) queue.push_back(name);
    }

    std::vector<std::string> sorted_order;
    size_t head = 0;
    while(head < queue.size()){
        std::string u = queue[head++];
        sorted_order.push_back(u);
        if (adj.count(u)) {
            for (const auto& v : adj.at(u)) {
                if (in_degree.count(v) && --in_degree.at(v) == 0) {
                    queue.push_back(v);
                }
            }
        }
    }

    if (sorted_order.size() != dependencies.size()) {
        std::cerr << "  -> ❌ ОШИБКА: Обнаружен цикл в зависимостях! Невозможно сгенерировать правильный CMake файл." << std::endl;
        return {};
    }
    return sorted_order;
}

void generateCMakeFile(const std::vector<std::string>& sortedPackages, const Dependencies& allDependencies) {
    fs::path cmakeFilePath = PROJECT_ROOT_DIR / LIBRARY_CMAKE_ROOT_DIR / CMAKE_DEPS_INCLUDE_FILE;
    std::cout << "\n--- Генерация файла " << CMAKE_DEPS_INCLUDE_FILE << " ---" << std::endl;

    std::ofstream outfile(cmakeFilePath);
    if (!outfile.is_open()) {
        std::cerr << "  -> ❌ ОШИБКА: Не удалось открыть файл для записи: " << cmakeFilePath.string() << std::endl;
        return;
    }

    outfile << "# Этот файл был сгенерирован автоматически менеджером пакетов Wudgine." << std::endl;
    outfile << "# НЕ РЕДАКТИРУЙТЕ ЕГО ВРУЧНУЮ!" << std::endl;
    outfile << std::endl;

    for (const auto& packageName : sortedPackages) {
        if (allDependencies.count(packageName) == 0) continue;
        const auto& info = allDependencies.at(packageName);

        fs::path packageDir = PROJECT_ROOT_DIR / DEPS_ROOT_DIR / info.name;
        if (fs::exists(packageDir)) {
            if (info.cmakeIntegration == CMakeIntegrationType::INCLUDE) {
                fs::path includePath = fs::path(LIBRARY_CMAKE_DEPS_FOLDER_NAME) / info.name / "include.cmake";
                outfile << "include(" << includePath.generic_string() << ")" << std::endl;
            } else {
                std::string cmakePath = (fs::path(LIBRARY_CMAKE_DEPS_FOLDER_NAME) / info.name).generic_string();
                outfile << "add_subdirectory(" << cmakePath << ")" << std::endl;
            }
        } else {
            std::cout << "  -> ⚠️ ВНИМАНИЕ: Каталог для пакета '" << packageName << "' не найден. Пропускается в CMake." << std::endl;
        }
    }

    std::cout << "  -> ✅ Файл " << cmakeFilePath.string() << " успешно сгенерирован." << std::endl;
}

void generateLinkerFile(const std::vector<std::string>& sortedPackages, const Dependencies& allDependencies) {
    fs::path linkerFilePath = PROJECT_ROOT_DIR / LIBRARY_CMAKE_ROOT_DIR / CMAKE_LIBS_INCLUDE_FILE;
    std::cout << "\n--- Генерация файла linkLibs.cmake ---" << std::endl;

    std::ofstream outfile(linkerFilePath);
    if (!outfile.is_open()) {
        std::cerr << "  -> ❌ ОШИБКА: Не удалось открыть файл для записи: " << linkerFilePath.string() << std::endl;
        return;
    }

    outfile << "# Этот файл был сгенерирован автоматически менеджером пакетов Wudgine." << std::endl;
    outfile << "# НЕ РЕДАКТИРУЙТЕ ЕГО ВРУЧНУЮ!" << std::endl;
    outfile << "# Он содержит команды для линковки всех необходимых библиотек." << std::endl;
    outfile << std::endl;

    outfile << "message(STATUS \"Wudgine: Linking project with managed dependencies...\")" << std::endl;

    for (const auto& packageName : sortedPackages) {
        if (allDependencies.count(packageName) == 0) continue;

        const auto& info = allDependencies.at(packageName);
        if (!info.linkLibraries.empty()) {
            outfile << "# Libraries from package: " << packageName << std::endl;
            for (const auto& libName : info.linkLibraries) {
                outfile << "target_link_libraries(WudgineProjectPackages INTERFACE " << libName << ")" << std::endl;
            }
            outfile << std::endl;
        }
    }

    std::cout << "  -> ✅ Файл " << linkerFilePath.string() << " успешно сгенерирован." << std::endl;
}

void determineAndSetCMakeIntegration(const fs::path& packagePath, PackageInfo& info) {
    if (fs::exists(packagePath / "include.cmake")) {
        info.cmakeIntegration = CMakeIntegrationType::INCLUDE;
    } else if (fs::exists(packagePath / "CMakeLists.txt")) {
        info.cmakeIntegration = CMakeIntegrationType::SUBDIRECTORY;
    } else {
        std::cout << "  -> ℹ️  Не найден ни CMakeLists.txt, ни include.cmake для " << info.name << ". Используется add_subdirectory по умолчанию." << std::endl;
        info.cmakeIntegration = CMakeIntegrationType::SUBDIRECTORY;
    }
}

// --- 3. ФУНКЦИИ УСТАНОВКИ ПО СТРАТЕГИЯМ ---

bool runPackageScripts(const PackageInfo& info, const fs::path& scriptSourceDir) {
    fs::path installScript = scriptSourceDir / "install.sh";
    if (!fs::exists(installScript)) {
        std::cerr << "  -> ❌ ОШИБКА: install.sh не найден в " << scriptSourceDir.string() << std::endl;
        return false;
    }

    fs::path WUDGINE_SYSTEM_SHARED_ROOT = fs::path("/Users/novaeiz/Wudafk/GameDev/Wudgine/system_shared");
    fs::path THIRD_PARTY_DEPS_SOURCES_DIR = fs::path(WUDGINE_SYSTEM_SHARED_ROOT / "ThirdPartyDependencySources");

    // --- 1. КРИТИЧЕСКОЕ ИЗМЕНЕНИЕ: ОПРЕДЕЛЕНИЕ ФИНАЛЬНОГО ПУТИ ---
    // Предполагаем, что конечный каталог для установленного пакета находится здесь.
    // Имя конечного каталога (например, "glfw") совпадает с именем пакета (info.name).
    fs::path FINAL_INSTALL_DIR = THIRD_PARTY_DEPS_SOURCES_DIR / (info.name + ".source");

    // --- 2. ПРОВЕРКА СУЩЕСТВОВАНИЯ ПАКЕТА ---
    // Проверяем, существует ли конечный каталог, и содержит ли он подкаталог 'include'
    // (ключевой артефакт установки для большинства библиотек, как показано в include.cmake).
    // if (fs::exists(FINAL_INSTALL_DIR) && fs::is_directory(FINAL_INSTALL_DIR) && fs::exists(FINAL_INSTALL_DIR / "include")) { //TODO:
    if (fs::exists(FINAL_INSTALL_DIR) && fs::is_directory(FINAL_INSTALL_DIR)) {
        std::cout << "  -> ℹ️  Пакет '" << info.name << "' уже установлен в " << FINAL_INSTALL_DIR.string() << ". Пропускаем установку/сборку." << std::endl;
        // Установка и сборка не требуются
        return true;
    }
    // -------------------------------------------------------------

    try {
        // fs::create_directories создает все недостающие родительские каталоги.
        // Если каталог уже существует, функция просто возвращает true.
        if (!fs::create_directories(THIRD_PARTY_DEPS_SOURCES_DIR)) {
            // Эта ветка редко срабатывает, т.к. функция создает директории,
            // но можно добавить проверку на всякий случай.
            if (!fs::exists(THIRD_PARTY_DEPS_SOURCES_DIR)) {
                std::cerr << "❌ ОШИБКА: Не удалось создать целевой каталог: " << THIRD_PARTY_DEPS_SOURCES_DIR.string() << std::endl;
                return false;
            }
        }
    } catch (const fs::filesystem_error& e) {
        // Ловим ошибку, если нет прав или возникла другая проблема с ФС.
        std::cerr << "❌ ОШИБКА: Проблема с файловой системой при создании каталога "
                  << THIRD_PARTY_DEPS_SOURCES_DIR.string() << ": " << e.what() << std::endl;
        return false;
    }

    std::string envVars = "WUDGINE_SYSTEM_SHARED_ROOT=" + WUDGINE_SYSTEM_SHARED_ROOT.string() + " PKG_VERSION=" + info.version + " THIRD_PARTY_DEPS_SOURCES_DIR=" + THIRD_PARTY_DEPS_SOURCES_DIR.string();
    std::string installCmd = envVars + " bash \"" + installScript.string() + "\"";
    if (!executeCommand(installCmd)) {
        return false;
    }

    fs::path buildScript = scriptSourceDir / "build.sh";
    if (fs::exists(buildScript)) {
        std::string buildCmd = envVars + " bash \"" + buildScript.string() + "\"";
        if (!executeCommand(buildCmd)) {
            return false;
        }
    }
    return true;
}

bool installGitClone(const PackageInfo& info) {
    std::cout << "  -> Применяется стратегия GIT_CLONE." << std::endl;
    fs::path installPath = PROJECT_ROOT_DIR / DEPS_ROOT_DIR / info.name;
    if (fs::exists(installPath)) {
        fs::remove_all(installPath);
    }
    std::string cmd = "git clone " + info.url + " " + installPath.string();
    return executeCommand(cmd);
}

bool installCustomScript(PackageInfo& info) {
    std::cout << "  -> Применяется стратегия CUSTOM_SCRIPT. Загрузка скриптов..." << std::endl;
    fs::path tmpCloneDir = PROJECT_ROOT_DIR / TMP_SCRIPTS_DIR / info.name;

    if (fs::exists(tmpCloneDir)) fs::remove_all(tmpCloneDir);
    fs::create_directories(tmpCloneDir);
    std::string cloneCmd = "git clone --depth 1 " + info.url + " " + tmpCloneDir.string();
    if (!executeCommand(cloneCmd)) {
        fs::remove_all(tmpCloneDir);
        return false;
    }

    fs::path destDir = PROJECT_ROOT_DIR / DEPS_ROOT_DIR / info.name;
    fs::create_directories(destDir);

    if (!runPackageScripts(info, tmpCloneDir)) {
        fs::remove_all(tmpCloneDir);
        return false;
    }

    fs::path cmakeListsFile = tmpCloneDir / "CMakeLists.txt";
    fs::path includeCmakeFile = tmpCloneDir / "include.cmake";

    if (fs::exists(includeCmakeFile)) {
        std::cout << "  -> Найден include.cmake, копирование в " << destDir.string() << std::endl;
        fs::copy(includeCmakeFile, destDir / "include.cmake", fs::copy_options::overwrite_existing);
        info.cmakeIntegration = CMakeIntegrationType::INCLUDE;
    } else if (fs::exists(cmakeListsFile)) {
        std::cout << "  -> Найден CMakeLists.txt, копирование в " << destDir.string() << std::endl;
        fs::copy(cmakeListsFile, destDir / "CMakeLists.txt", fs::copy_options::overwrite_existing);
        info.cmakeIntegration = CMakeIntegrationType::SUBDIRECTORY;
    } else {
        std::cout << "  -> ℹ️  CMake-файл не найден в репозитории скриптов. Предполагается, что install.sh создал его сам." << std::endl;
        determineAndSetCMakeIntegration(destDir, info);
    }

    fs::remove_all(tmpCloneDir);
    return true;
}

bool installLocal(PackageInfo& info) {
    fs::path srcPath = info.url;
    fs::path destPath = PROJECT_ROOT_DIR / DEPS_ROOT_DIR / info.name;

    std::cout << "  -> Применяется стратегия LOCAL_PATH (создание символической ссылки)." << std::endl;
    try {
        if (fs::exists(destPath)) {
            fs::remove_all(destPath);
        }
        fs::create_directories(destPath.parent_path());
        fs::create_directory_symlink(srcPath, destPath);
        std::cout << "  -> ✅ Ссылка создана: " << destPath.string() << " -> " << srcPath.string() << std::endl;

        determineAndSetCMakeIntegration(srcPath, info);

        return true;
    } catch (const fs::filesystem_error& e) {
        std::cerr << "  -> ❌ Ошибка файловой системы: " << e.what() << std::endl;
        std::cerr << "  -> ℹ️  Подсказка для Windows: для создания символических ссылок может потребоваться запуск с правами администратора или включенный 'Режим разработчика'." << std::endl;
        return false;
    }
}


std::string toLower(const std::string& str) {
    // 1. Создаем копию входной строки.
    std::string result = str;

    // 2. Используем std::transform для применения функции к каждому символу.
    // std::transform(начало_диапазона, конец_диапазона, начало_целевого_диапазона, функция);
    std::transform(result.begin(), result.end(), result.begin(),
        // 3. Лямбда-функция или функтор, который вызывает std::tolower
        [](unsigned char c){ return std::tolower(c); }
    );

    return result;
}
//
// --- 4. ПАРСИНГ МАНИФЕСТА И ДИСПЕТЧЕР ---

Dependencies readPackagesFile(const fs::path& path, const fs::path& basePath) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл: " + path.string());
    }
    if (file.peek() == std::ifstream::traits_type::eof()) {
        std::cout << "  -> ⚠️ ВНИМАНИЕ: Файл " << path.string() << " пуст. Зависимости не найдены." << std::endl;
        return {};
    }
    try {
        json data = json::parse(file);
        Dependencies deps;
        if (data.contains("dependencies") && data["dependencies"].is_object()) {
            for (auto& [name, value] : data["dependencies"].items()) {
                if (!value.is_string()) continue;
                PackageInfo info;
                info.name = toLower(name);
                std::string valueStr = value.get<std::string>();
                if (valueStr.rfind("file:", 0) == 0) {
                    info.strategy = InstallStrategy::LOCAL_PATH;
                    fs::path relativePath = valueStr.substr(5);
                    info.url = fs::canonical(basePath / relativePath).string();
                } else if (valueStr.rfind("http", 0) == 0 || valueStr.rfind("git", 0) == 0) {
                    info.strategy = InstallStrategy::GIT_URL_EXPLICIT;
                    info.url = valueStr;
                } else {
                    info.strategy = InstallStrategy::CUSTOM_SCRIPT;
                    info.version = valueStr;
                    info.url = BASE_SCRIPT_REPO_URL + name + ".git";
                    info.isConventionGenerated = true;
                }
                deps[name] = info;
            }
        }
        return deps;
    } catch (const json::parse_error& e) {
        throw std::runtime_error("Ошибка парсинга JSON в " + path.string() + ": " + std::string(e.what()));
    }
}

void finalizeConventionStrategy(PackageInfo& info) {
    if (!info.isConventionGenerated) return;
    if (!fetchAndCheckRemoteManifest(info)) {
        std::cout << "  -> Переключение стратегии на GIT_URL_EXPLICIT (простой Git-клон)." << std::endl;
        info.strategy = InstallStrategy::GIT_URL_EXPLICIT;
        info.url = BASE_SCRIPT_REPO_URL + info.name + ".git";
    }
}

PackageInfo createConventionPackageInfo(const std::string& name, const std::string& value) {
    PackageInfo info;
    info.name = toLower(name);
    if (value.rfind("file:", 0) == 0) {
        info.strategy = InstallStrategy::LOCAL_PATH;
        info.url = value.substr(5);
        info.isConventionGenerated = false;
    } else {
        info.strategy = InstallStrategy::CUSTOM_SCRIPT;
        info.version = value;
        info.url = BASE_SCRIPT_REPO_URL + name + ".git";
        info.isConventionGenerated = true;
    }
    return info;
}

bool installPackage(PackageInfo& info) {
    std::cout << "\n--- Установка пакета: " << info.name << " ---" << std::endl;
    fs::path installPath = PROJECT_ROOT_DIR / DEPS_ROOT_DIR / info.name;

    if (info.strategy != InstallStrategy::CUSTOM_SCRIPT && fs::exists(installPath) && !fs::is_empty(installPath)) {
        std::cout << "  -> Пакет уже установлен. Чтение его зависимостей..." << std::endl;
        fs::path dependencyManifestBasePath;
        if (info.strategy == InstallStrategy::LOCAL_PATH) {
            dependencyManifestBasePath = fs::path(info.url).parent_path();
            determineAndSetCMakeIntegration(fs::path(info.url), info);
        } else {
            dependencyManifestBasePath = installPath;
            determineAndSetCMakeIntegration(installPath, info);
        }
        readManifestData(installPath, info, dependencyManifestBasePath);
        return true;
    }

    bool success = false;
    switch (info.strategy) {
        case InstallStrategy::GIT_URL_EXPLICIT: {
            if (info.isConventionGenerated && !info.version.empty()) {
                if (fs::exists(installPath)) fs::remove_all(installPath);

                // <<< ИЗМЕНЕНИЕ: Обработка "auto" для Git >>>
                if (info.version == "auto" || info.version == "*" || info.version == "latest") {
                    std::cout << "  -> [GIT] Версия 'auto'. Попытка клонировать ветку 'main'..." << std::endl;
                    std::string cmd_main = "git clone --depth 1 -b main " + info.url + " " + installPath.string();
                    success = executeCommand(cmd_main);
                    if (!success) {
                        std::cout << "  -> [GIT] Не удалось клонировать 'main'. Попытка клонировать ветку 'master'..." << std::endl;
                        std::string cmd_master = "git clone --depth 1 -b master " + info.url + " " + installPath.string();
                        success = executeCommand(cmd_master);
                    }
                } else {
                    // Стандартная логика для конкретной версии (тега)
                    std::string cmd = "git clone -b " + info.version + " --depth 1 " + info.url + " " + installPath.string();
                    success = executeCommand(cmd);
                }
            } else {
                success = installGitClone(info);
            }
            if (success) determineAndSetCMakeIntegration(installPath, info);
            break;
        }
        case InstallStrategy::LOCAL_PATH:
            success = installLocal(info);
            if (success && checkLocalPackageForScripts(fs::path(info.url))) {
                std::cout << "  -> Найдены скрипты для локального пакета. Запуск из: " << info.url << std::endl;
                success = runPackageScripts(info, fs::path(info.url));
            }
            break;
        case InstallStrategy::CUSTOM_SCRIPT:
            // PKG_VERSION будет "auto", что может потребовать доработки в файлах install.sh
            success = installCustomScript(info);
            break;
        default:
            std::cerr << "  -> ❌ ОШИБКА: Неизвестная стратегия для " << info.name << std::endl;
            return false;
    }

    if (success) {
        fs::path dependencyManifestBasePath;
        if (info.strategy == InstallStrategy::LOCAL_PATH) {
            dependencyManifestBasePath = fs::path(info.url).parent_path();
        } else {
            dependencyManifestBasePath = installPath;
        }
        readManifestData(installPath, info, dependencyManifestBasePath);
    }
    return success;
}

// --- 5. ОСНОВНОЙ РАБОЧИЙ ПРОЦЕСС ---

void cleanupTempScripts() {
    fs::path tmpRootDir = PROJECT_ROOT_DIR / TMP_SCRIPTS_DIR;
    if (fs::exists(tmpRootDir)) {
        std::cout << "\n--- Очистка: Удаление временного каталога скриптов..." << std::endl;
        try {
            fs::remove_all(tmpRootDir);
        } catch (const fs::filesystem_error& e) {
            std::cerr << "  -> ❌ ОШИБКА ОЧИСТКИ: " << e.what() << std::endl;
        }
    }
}

void runInstallCommand(const std::string& packagesFilePath) {
    std::cout << "=== Запуск команды 'install' ===" << std::endl;
    std::cout << "Корневой каталог проекта: " << PROJECT_ROOT_DIR.string() << std::endl;

    if (!startSudoTimer()) {
        cleanupTempScripts();
        exit(1);
    }

    try {
        Dependencies dependencies = readPackagesFile(packagesFilePath, PROJECT_ROOT_DIR);
        std::vector<std::string> work_queue;
        for (const auto& pair : dependencies) {
            work_queue.push_back(pair.first);
        }

        std::cout << "\n--- Начало разрешения дерева зависимостей ---" << std::endl;
        size_t head = 0;
        bool allSuccessful = true;

        while (head < work_queue.size()) {
            std::string current_name = work_queue[head++];
            PackageInfo& info = dependencies.at(current_name);

            // <<< ИЗМЕНЕНИЕ: Основная логика проверки локального репозитория. >>>
            // Проверяем, если это зависимость вида "имя": "версия"
            // <<< ИЗМЕНЕНИЕ: Логика осталась прежней, но теперь она вызывает обновленную, более мощную функцию поиска >>>
            if (info.strategy == InstallStrategy::CUSTOM_SCRIPT && info.isConventionGenerated) {
                // info.version здесь - это строка требования, например "^1.2.3" или "auto"
                fs::path localPath = findPackageInLocalRepositories(info.name, info.version);
                if (!localPath.empty()) {
                    std::cout << "  -> Переключение на стратегию LOCAL_PATH для пакета " << info.name << std::endl;
                    info.strategy = InstallStrategy::LOCAL_PATH;
                    info.url = localPath.string();
                    // Важно: нужно обновить версию в info до конкретной найденной, а не оставлять "^1.2.3"
                    info.version = readPackageInfoFromManifest(localPath / PACKAGE_MANIFEST_FILE).second;
                    info.isConventionGenerated = false;
                }
            }
            // <<< КОНЕЦ ИЗМЕНЕНИЯ >>>


            if (info.isConventionGenerated) {
                // <<< ВАЖНОЕ ЗАМЕЧАНИЕ >>>
                // Если мы дошли сюда с версией типа "^1.2.3", то это значит, что локально
                // пакет не найден. Текущая реализация не может найти "лучшую" версию
                // из удаленного Git-репозитория (это требует сканирования всех тегов, что
                // очень сложно и медленно). Поэтому для Git будет работать только
                // "auto" или точная версия. `finalizeConventionStrategy` просто
                // переключит стратегию на GIT_URL_EXPLICIT.
                finalizeConventionStrategy(info);
            }

            // if (!installPackage(info)) {
            //     std::cerr << "\n  -> ❌ ОШИБКА: Установка пакета '" << current_name << "' не удалась." << std::endl;
            //     allSuccessful = false;
            //     continue;
            // }
            // Обработка установки
            if (!installPackage(info)) {
                // --- КРИТИЧЕСКОЕ ИЗМЕНЕНИЕ: Немедленное завершение при ошибке ---
                std::cerr << "\n  -> ❌ КРИТИЧЕСКАЯ ОШИБКА: Установка пакета '" << current_name << "' не удалась. Аварийное завершение." << std::endl;
                stopSudoTimer(); // Остановка фонового таймера sudo
                cleanupTempScripts(); // Очистка временных файлов
                exit(1); // Немедленное завершение программы с кодом ошибки
                // -----------------------------------------------------------------
            }

            if (!info.internalDependencies.empty()) {
                std::cout << "  -> Найдены вложенные зависимости для '" << current_name << "': ";
                for (const auto& [dep_name, dep_value] : info.internalDependencies) {
                    std::cout << dep_name << "@" << dep_value << " ";
                    if (dependencies.find(dep_name) == dependencies.end()) {
                        std::cout << "(новый) ";
                        dependencies[dep_name] = createConventionPackageInfo(dep_name, dep_value);
                        work_queue.push_back(dep_name);
                    }
                }
                std::cout << std::endl;
            }
        }

        std::cout << "\n--- Разрешение зависимостей завершено ---" << std::endl;

        if (allSuccessful) {
            std::cout << "\n✅ Все пакеты дерева зависимостей успешно установлены." << std::endl;
            std::vector<std::string> sorted = topologicalSort(dependencies);
            if (!sorted.empty()) {
                generateCMakeFile(sorted, dependencies);
                generateLinkerFile(sorted, dependencies);
            }
        } else {
            std::cout << "\n⚠️ Установка завершена с ошибками. Проверьте логи выше." << std::endl;
        }

        stopSudoTimer();

    } catch (const std::exception& e) {
        std::cerr << "\n❌ КРИТИЧЕСКАЯ ОШИБКА: " << e.what() << std::endl;
        stopSudoTimer();
        cleanupTempScripts();
        exit(1);
    }

    cleanupTempScripts();
    std::cout << "===============================" << std::endl;
}

// --- 6. MAIN ---
int main(int argc, char* argv[]) {
    PROJECT_ROOT_DIR = fs::current_path();
    try {
         fs::create_directories(PROJECT_ROOT_DIR / LIBRARY_ROOT_DIR);
    } catch (const fs::filesystem_error& e) {
         std::cerr << "❌ ОШИБКА: Не удалось создать каталог " << LIBRARY_ROOT_DIR << ": " << e.what() << std::endl;
         return 1;
    }

    if (argc < 2) {
        std::cout << "--- Менеджер Пакетов Wudgine ---\n";
        std::cout << "Использование: wpn <команда> [аргументы]\n";
        std::cout << "Доступные команды:\n";
        std::cout << "  install [путь_к_packages.json] - Устанавливает зависимости.\n";
        return 0;
    }

    std::string command = argv[1];
    std::transform(command.begin(), command.end(), command.begin(),
                    [](unsigned char c){ return std::tolower(c); });

    if (command == "install") {
        std::string packagesPath = "packages.json";
        if (argc > 2) PROJECT_ROOT_DIR = argv[2];
        runInstallCommand(packagesPath);
    } else {
        std::cerr << "❌ Ошибка: Неизвестная команда '" << command << "'.\n";
        return 1;
    }
    return 0;
}