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
#include "include/Version.h"

using json = nlohmann::json;
namespace fs = std::filesystem;

// --- 1. ОПРЕДЕЛЕНИЯ ТИПОВ И КОНСТАНТ ---


const std::string DEPENDENCY_INSTALL_FOLDER_NAME = "install";

enum class CacheSearchType {
    ANY,          // Искать любой тип пакета (основной или .install)
    MAIN_ONLY,    // Искать только основной пакет (name@version)
    SOURCE_ONLY   // Искать только .install пакет (name.install@version)
};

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
    std::string installMethod;
    bool requiresScripts = false;
    bool isConventionGenerated = false;
    std::map<std::string, std::string> internalDependencies;
    std::vector<std::string> linkLibraries;
    bool requiresAdmin = false;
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


// <<< Список путей к локальным репозиториям пакетов. >>>
const std::string USER_RELATIVE_SYSTEM_WUDGINE_ROOT = ".wudgine";
const std::string USER_RELATIVE_SHARED_DATA_ROOT = USER_RELATIVE_SYSTEM_WUDGINE_ROOT + "/" + "shared_data";
const std::string USER_RELATIVE_SHARED_DATA_ADDITIVE_ROOT = USER_RELATIVE_SYSTEM_WUDGINE_ROOT + "/" + "shared_data_additive";
const std::string USER_RELATIVE_DependencySources_ROOT = USER_RELATIVE_SHARED_DATA_ROOT + "/" + "packages";
const std::string USER_RELATIVE_DependencySources_ADDITIVE_ROOT = USER_RELATIVE_SHARED_DATA_ADDITIVE_ROOT + "/" + "packages";
const std::string USER_RELATIVE_ThirdPartyDependencySources_ROOT = USER_RELATIVE_SHARED_DATA_ROOT + "/" + "packages_install";
const std::string USER_RELATIVE_ThirdPartyDependencySources_ADDITIVE_ROOT = USER_RELATIVE_SHARED_DATA_ADDITIVE_ROOT + "/" + "packages_install";



// <<< Список путей к локальным репозиториям пакетов. >>>
const std::vector<fs::path> USER_RELATIVE_LOCAL_PACKAGE_REPOSITORIES = {
    USER_RELATIVE_DependencySources_ROOT,
    USER_RELATIVE_DependencySources_ADDITIVE_ROOT,
};

// <<< Список путей к локальным кэшам уже собранных .install пакетов. >>>
const std::vector<fs::path> USER_RELATIVE_LOCAL_INSTALL_PACKAGE_REPOSITORIES = {
    USER_RELATIVE_ThirdPartyDependencySources_ROOT,
    USER_RELATIVE_ThirdPartyDependencySources_ADDITIVE_ROOT,
};

// <<< Глобальная переменная для хранения полных, вычисленных путей. >>>
std::vector<fs::path> G_LOCAL_PACKAGE_REPOSITORIES;
std::vector<fs::path> G_LOCAL_INSTALL_PACKAGE_REPOSITORIES;
fs::path G_USER_RELATIVE_DependencySources_ROOT;
fs::path G_USER_RELATIVE_ThirdPartyDependencySources_ROOT;

// // <<< Список путей к локальным репозиториям пакетов. >>>
// const std::vector<fs::path> LOCAL_PACKAGE_REPOSITORIES = {
//     "/Users/novaeiz/Wudafk/GameDev/Wudgine/Wudgine.Packages",
//     "/Users/novaeiz/Wudafk/GameDev/Wudgine/Wudgine.Packages.third_party",
//     // "/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/src",
//     // "/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/modules/Wudgine/modules"
//     // Пример для Windows: "C:/Users/YourUser/Documents/WudginePackages"
// };

// // <<< Список путей к локальным кэшам уже собранных .install пакетов. >>>
// const std::vector<fs::path> LOCAL_INSTALL_PACKAGE_REPOSITORIES = {
//     "/Users/novaeiz/Wudafk/GameDev/Wudgine/system_shared/LocalThirdPartyDependencySources"
//     // Например: "/opt/wudgine_cache/installed"
// };

// --- Вставьте этот код в раздел 2. ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ---

// <<< НОВАЯ ФУНКЦИЯ: Поиск готового .install пакета в локальных prebuilt-репозиториях >>>
fs::path findInstallPackage(const std::string& name, const std::string& version) {
    std::cout << "  -> [LOCAL INSTALL CACHE] Поиск готового пакета " << name << "@" << version << "..." << std::endl;

    std::string installPackageName = name + "." + DEPENDENCY_INSTALL_FOLDER_NAME + "@" + version;

    for (const auto& repoPath : G_LOCAL_INSTALL_PACKAGE_REPOSITORIES) {
        if (!fs::exists(repoPath) || !fs::is_directory(repoPath)) continue;

        fs::path potentialPath = repoPath / installPackageName;
        if (fs::exists(potentialPath) && fs::is_directory(potentialPath)) {
            // Проверяем валидность, ищем маркер .wpn_success
            if (fs::exists(potentialPath / ".wpn_success")) {
                std::cout << "  -> [LOCAL PREBUILT CACHE] ✅ Найден валидный пакет в: " << potentialPath.string() << std::endl;
                return potentialPath;
            } else {
                std::cout << "  -> [LOCAL INSTALL CACHE] ⚠️  Найден пакет, но он неполный (нет .wpn_success). Игнорируется." << std::endl;
            }
        }
    }

    std::cout << "  -> [LOCAL PREBUILT CACHE] ℹ️  Готовый пакет не найден." << std::endl;
    return {};
}

//==

// НОВЫЕ ФУНКЦИИ ДЛЯ УПРАВЛЕНИЯ SUDO

// <<< НОВАЯ ФУНКЦИЯ: Поиск пакета в системном кэше (DependencySources и т.д.) >>>
// ЗАМЕНИТЕ ВСЮ СТАРУЮ ФУНКЦИЮ findPackageInSystemCache НА ЭТУ
fs::path findPackageInSystemCache(const std::string& name, const std::string& version, CacheSearchType searchType = CacheSearchType::ANY) {
    std::cout << "  -> [SYS CACHE] Поиск пакета " << name << "@" << version << " в системном кэше..." << std::endl;

    // Create a new vector to hold the combined result
    std::vector<fs::path> SYSTEM_CACHE_DIRECTORIES = G_LOCAL_PACKAGE_REPOSITORIES;

    // Insert all elements from the second vector into the end of the new one
    SYSTEM_CACHE_DIRECTORIES.insert(
        SYSTEM_CACHE_DIRECTORIES.end(),
        G_LOCAL_INSTALL_PACKAGE_REPOSITORIES.begin(),
        G_LOCAL_INSTALL_PACKAGE_REPOSITORIES.end()
    );

    std::string versionedName = name + "@" + version;
    std::string sourceVersionedName = name + "." + DEPENDENCY_INSTALL_FOLDER_NAME + "@" + version;

    for (const auto& cacheDir : SYSTEM_CACHE_DIRECTORIES) {
        // --- Блок поиска ОСНОВНОГО пакета ---
        if (searchType == CacheSearchType::ANY || searchType == CacheSearchType::MAIN_ONLY) {
            fs::path potentialPath = cacheDir / versionedName;
            if (fs::exists(potentialPath) && fs::is_directory(potentialPath)) {
                if (fs::exists(potentialPath / ".wpn_success")) {
                    std::cout << "  -> [SYS CACHE] ✅ Найден валидный кэш основного пакета в: " << potentialPath.string() << std::endl;
                    return potentialPath;
                } else {
                    std::cout << "  -> [SYS CACHE] ⚠️  Обнаружен неполный кэш (отсутствует .wpn_success). Удаление..." << std::endl;
                    try { fs::remove_all(potentialPath); } catch (const fs::filesystem_error& e) { std::cerr << "  -> [SYS CACHE] ❌ Не удалось удалить неполный кэш: " << e.what() << std::endl; }
                }
            }
        }

        // --- Блок поиска .SOURCE пакета ---
        if (searchType == CacheSearchType::ANY || searchType == CacheSearchType::SOURCE_ONLY) {
            fs::path potentialSourcePath = cacheDir / sourceVersionedName;
            if (fs::exists(potentialSourcePath) && fs::is_directory(potentialSourcePath)) {
                 if (fs::exists(potentialSourcePath / ".wpn_success")) {
                    std::cout << "  -> [SYS CACHE] ✅ Найден валидный кэш ." + DEPENDENCY_INSTALL_FOLDER_NAME + " пакета в: " << potentialSourcePath.string() << std::endl;
                    return potentialSourcePath;
                } else {
                     std::cout << "  -> [SYS CACHE] ⚠️  Обнаружен неполный кэш ." + DEPENDENCY_INSTALL_FOLDER_NAME + " пакета (отсутствует .wpn_success). Удаление..." << std::endl;
                    try { fs::remove_all(potentialSourcePath); } catch (const fs::filesystem_error& e) { std::cerr << "  -> [SYS CACHE] ❌ Не удалось удалить неполный кэш: " << e.what() << std::endl; }
                }
            }
        }
    }

    std::cout << "  -> [SYS CACHE] ℹ️  Пакет не найден в системном кэше." << std::endl;
    return {};
}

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

// Инициализирует глобальные пути к локальным репозиториям >>>
void initializeLocalRepositories() {
    // Получаем домашний каталог из переменной окружения HOME
    const char* homeDir = getenv("HOME");
    if (!homeDir) {
        throw std::runtime_error("Критическая ошибка: Не удалось определить домашний каталог (переменная окружения HOME не установлена).");
    }
    fs::path homePath(homeDir);

    // Очищаем глобальные векторы на случай повторного вызова
    G_LOCAL_PACKAGE_REPOSITORIES.clear();
    G_LOCAL_INSTALL_PACKAGE_REPOSITORIES.clear();

    // 1. Сначала заполняем пути, жестко заданные в коде
    for (const auto& relativePathStr : USER_RELATIVE_LOCAL_PACKAGE_REPOSITORIES) {
        G_LOCAL_PACKAGE_REPOSITORIES.push_back(homePath / relativePathStr);
    }
    for (const auto& relativePathStr : USER_RELATIVE_LOCAL_INSTALL_PACKAGE_REPOSITORIES) {
        G_LOCAL_INSTALL_PACKAGE_REPOSITORIES.push_back(homePath / relativePathStr);
    }

    G_USER_RELATIVE_DependencySources_ROOT = homePath / USER_RELATIVE_DependencySources_ROOT;
    G_USER_RELATIVE_ThirdPartyDependencySources_ROOT = homePath / USER_RELATIVE_ThirdPartyDependencySources_ROOT;

    if (!fs::exists(G_USER_RELATIVE_DependencySources_ROOT)) {
        fs::create_directories(G_USER_RELATIVE_DependencySources_ROOT);
    }
    if (!fs::exists(G_USER_RELATIVE_ThirdPartyDependencySources_ROOT)) {
        fs::create_directories(G_USER_RELATIVE_ThirdPartyDependencySources_ROOT);
    }

    // --- НАЧАЛО НОВОЙ ЛОГИКИ ---
    // 2. Затем ищем конфигурационный файл и добавляем пути из него
    fs::path configPath = homePath / ".wudgine" / "wudgine.config.json";
    if (fs::exists(configPath)) {
        std::cout << "  -> [CONFIG] Найден системный конфигурационный файл: " << configPath.string() << std::endl;
        try {
            std::ifstream configFile(configPath);
            json data = json::parse(configFile);

            // Добавляем пути для обычных пакетов
            if (data.contains("USER_RELATIVE_LOCAL_PACKAGE_REPOSITORIES") && data["USER_RELATIVE_LOCAL_PACKAGE_REPOSITORIES"].is_array()) {
                for (const auto& pathStr : data["USER_RELATIVE_LOCAL_PACKAGE_REPOSITORIES"]) {
                    if (pathStr.is_string()) {
                        fs::path newPath = homePath / pathStr.get<std::string>();
                        G_LOCAL_PACKAGE_REPOSITORIES.push_back(newPath);
                        std::cout << "    -> [CONFIG] Добавлен путь к репозиторию пакетов: " << newPath.string() << std::endl;
                    }
                }
            }

            // Добавляем пути для .install пакетов
            if (data.contains("USER_RELATIVE_LOCAL_INSTALL_PACKAGE_REPOSITORIES") && data["USER_RELATIVE_LOCAL_INSTALL_PACKAGE_REPOSITORIES"].is_array()) {
                for (const auto& pathStr : data["USER_RELATIVE_LOCAL_INSTALL_PACKAGE_REPOSITORIES"]) {
                    if (pathStr.is_string()) {
                        fs::path newPath = homePath / pathStr.get<std::string>();
                        G_LOCAL_INSTALL_PACKAGE_REPOSITORIES.push_back(newPath);
                        std::cout << "    -> [CONFIG] Добавлен путь к репозиторию .install пакетов: " << newPath.string() << std::endl;
                    }
                }
            }
        } catch (const json::parse_error& e) {
            std::cerr << "  -> ⚠️ ВНИМАНИЕ: Ошибка парсинга файла wudgine.system.config.json: " << e.what() << std::endl;
            // Продолжаем работу с путями по умолчанию
        }
    }
    // --- КОНЕЦ НОВОЙ ЛОГИКИ ---
}

// --- Вставьте этот код в раздел 2. ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ---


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

    for (const auto& repoPath : G_LOCAL_PACKAGE_REPOSITORIES) {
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
        // --- КЛЮЧЕВОЕ ИСПРАВЛЕНИЕ: Очищаем вектор перед чтением, чтобы избежать дублирования ---
        info.linkLibraries.clear();
        // -------------------------------------------------------------------------------------

        std::ifstream file(manifestPath);
        if (!file.is_open() || file.peek() == std::ifstream::traits_type::eof()) return;

        json data = json::parse(file);

        // <<<Читаем новое поле "install" >>>
        if (data.contains("install") && data["install"].is_string()) {
            info.installMethod = data["install"].get<std::string>();
        }

        // <<< Читаем флаг requires_admin >>>
        if (data.contains("requires_admin") && data["requires_admin"].is_boolean()) {
            info.requiresAdmin = data["requires_admin"].get<bool>();
        }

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

// --- Вставьте этот код в раздел 2. ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ---

// <<< НОВАЯ ФУНКЦИЯ: Скачивает и парсит manifest, чтобы получить ключевые поля >>>
bool fetchRemoteManifestInfo(PackageInfo& info) {
    std::string rawUrl = info.url;
    if (rawUrl.size() > 4 && rawUrl.substr(rawUrl.size() - 4) == ".git") {
        rawUrl.resize(rawUrl.size() - 4);
    }
    size_t ghPos = rawUrl.find("github.com");
    if (ghPos != std::string::npos) {
        rawUrl.replace(ghPos, 10, "raw.githubusercontent.com");
    }
    rawUrl += "/main/" + PACKAGE_MANIFEST_FILE;

    fs::path tempFile = PROJECT_ROOT_DIR / LIBRARY_ROOT_DIR / "temp_manifest_check.json";
    std::string curlCmd = "curl -sS -L -f \"" + rawUrl + "\" -o \"" + tempFile.string() + "\"";

    if (std::system(curlCmd.c_str()) != 0) {
        if (fs::exists(tempFile)) fs::remove(tempFile);
        return false;
    }

    try {
        readManifestData(tempFile.parent_path(), info, tempFile.parent_path());
    } catch (const std::exception& e) {
        std::cerr << "  -> ⚠️ Ошибка при парсинге удаленного манифеста для " << info.name << ": " << e.what() << std::endl;
        if (fs::exists(tempFile)) fs::remove(tempFile);
        return false;
    }

    if (fs::exists(tempFile)) fs::remove(tempFile);
    return true;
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

// ЗАМЕНИТЕ ВСЮ ФУНКЦИЮ generateCMakeFile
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

        std::string versionedName = info.name + "@" + info.version;
        fs::path packageDir = PROJECT_ROOT_DIR / DEPS_ROOT_DIR / versionedName;

        // --- НАЧАЛО ИЗМЕНЕНИЯ ---
        // Добавляем ТОЛЬКО основной пакет. Его задача - правильно подключить всё остальное.
        if (fs::exists(packageDir)) {
             std::cout << "  -> ℹ️  Добавление пакета '" << packageName << "' в CMake." << std::endl;
            if (info.cmakeIntegration == CMakeIntegrationType::INCLUDE) {
                fs::path includePath = fs::path(LIBRARY_CMAKE_DEPS_FOLDER_NAME) / versionedName / "include.cmake";
                outfile << "include(" << includePath.generic_string() << ")" << std::endl;
            } else {
                std::string cmakePath = (fs::path(LIBRARY_CMAKE_DEPS_FOLDER_NAME) / versionedName).generic_string();
                outfile << "add_subdirectory(" << cmakePath << ")" << std::endl;
            }
             std::cout << "  -> ℹ️ 2 Добавление пакета '" << packageName << "' в CMake." << std::endl;

        } else {
            // Эта ветка может сработать, если симлинк был удален после разрешения зависимостей, но до генерации
            std::cout << "  -> ⚠️ ВНИМАНИЕ: Каталог для основного пакета '" << packageName << "' не найден. Пропускается в CMake." << std::endl;
        }
        // --- КОНЕЦ ИЗМЕНЕНИЯ ---
        // Блок, который добавлял .install пакет, полностью удалён.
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

void ensureSourcePackageSymlink(const PackageInfo& info) {
    std::string sourceVersionedName = info.name + "." + DEPENDENCY_INSTALL_FOLDER_NAME + "@" + info.version;
    fs::path sourceSymlinkPath = PROJECT_ROOT_DIR / DEPS_ROOT_DIR / sourceVersionedName;

    // Если симлинк уже есть, ничего не делаем
    if (fs::exists(sourceSymlinkPath)) {
        return;
    }

    // Если его нет, ищем .install пакет в системном кэше
    fs::path cachedSourcePath = findPackageInSystemCache(info.name, info.version, CacheSearchType::SOURCE_ONLY);

    if (!cachedSourcePath.empty()) {
        std::cout << "  -> [SYSTEM] Найден ." + DEPENDENCY_INSTALL_FOLDER_NAME + " пакет в кэше. Создание симлинка..." << std::endl;
        try {
            fs::create_directories(sourceSymlinkPath.parent_path());
            fs::create_directory_symlink(cachedSourcePath, sourceSymlinkPath);
            std::cout << "  -> ✅ Символическая ссылка для ." + DEPENDENCY_INSTALL_FOLDER_NAME + " пакета успешно создана." << std::endl;
        } catch (const fs::filesystem_error& e) {
            std::cerr << "  -> ❌ Ошибка при создании ." + DEPENDENCY_INSTALL_FOLDER_NAME + " симлинка из кэша: " << e.what() << std::endl;
        }
    }
}

bool createSourcePackageSymlink(const PackageInfo& info) {
    // Создаем имена с версией
    std::string sourcePackageName = info.name + "." + DEPENDENCY_INSTALL_FOLDER_NAME + "@" + info.version;
    std::string symlinkName = info.name + "." + DEPENDENCY_INSTALL_FOLDER_NAME + "@" + info.version;

    fs::path sourcePackagePath = G_USER_RELATIVE_ThirdPartyDependencySources_ROOT / sourcePackageName;
    fs::path symlinkPath = PROJECT_ROOT_DIR / DEPS_ROOT_DIR / symlinkName;

    // Проверяем, существует ли исходный пакет
    if (!fs::exists(sourcePackagePath) || !fs::is_directory(sourcePackagePath)) {
        std::cout << "  -> ⚠️ ВНИМАНИЕ: Исходный пакет '" << sourcePackageName << "' не найден в " << sourcePackagePath.string() << ". Пропускаем создание символической ссылки." << std::endl;
        return false;
    }

    try {
        // Удаляем существующую ссылку, если она есть
        if (fs::exists(symlinkPath)) {
            fs::remove_all(symlinkPath);
        }

        // Создаем родительские директории
        fs::create_directories(symlinkPath.parent_path());

        // Создаем символическую ссылку
        fs::create_directory_symlink(sourcePackagePath, symlinkPath);
        std::cout << "  -> ✅ Создана символическая ссылка для .source пакета: " << symlinkPath.string() << " -> " << sourcePackagePath.string() << std::endl;

        return true;
    } catch (const fs::filesystem_error& e) {
        std::cerr << "  -> ❌ Ошибка при создании символической ссылки для ." + DEPENDENCY_INSTALL_FOLDER_NAME + " пакета '" << info.name << "': " << e.what() << std::endl;
        return false;
    }
}

// ЗАМЕНИТЕ ВСЮ ФУНКЦИЮ runPackageScripts
// ЗАМЕНИТЕ ВСЮ ФУНКЦИЮ runPackageScripts
bool runPackageScripts(const PackageInfo& info, const fs::path& scriptSourceDir) {
    std::string sourcePackageName = info.name + "." + DEPENDENCY_INSTALL_FOLDER_NAME + "@" + info.version;
    fs::path FINAL_INSTALL_DIR = G_USER_RELATIVE_ThirdPartyDependencySources_ROOT / sourcePackageName;

    // 1. Проверяем, не собран ли пакет уже в ОСНОВНОМ системном кэше.
    if (fs::exists(FINAL_INSTALL_DIR) && fs::exists(FINAL_INSTALL_DIR / ".wpn_success")) {
        std::cout << "  -> [BUILD CACHE] ✅ Найден валидный собранный пакет в " << FINAL_INSTALL_DIR.string() << ". Пропускаем." << std::endl;
        createSourcePackageSymlink(info);
        return true;
    }

    if (info.installMethod.empty()) return false;

    // --- НАЧАЛО ИСПРАВЛЕНИЯ ---
    // 2. Если не собран, ищем ГОТОВЫЙ пакет в ЛОКАЛЬНОМ INSTALL-КЭШЕ.
    fs::path installPath = findInstallPackage(info.name, info.version);
        std::cout << "  -> [INSTALL HIT] installPath = " << installPath << std::endl;

    if (!installPath.empty()) {
        // НАШЛИ! "Засеиваем" основной кэш, создавая симлинк из нашего install-хранилища.
        std::cout << "  -> [INSTALL HIT] Найден готовый пакет. Перенос в системный кэш..." << std::endl;
        try {
            fs::create_directory_symlink(installPath, FINAL_INSTALL_DIR);
            std::cout << "  -> ✅ Системный кэш обновлен из install-репозитория." << std::endl;
            createSourcePackageSymlink(info); // Создаем симлинк в проекте
        } catch (const fs::filesystem_error& e) {
            throw std::runtime_error("Не удалось скопировать install пакет в системный кэш: " + std::string(e.what()));
        }
        return true; // Сборка не нужна, выходим.
    }
    // --- КОНЕЦ ИСПРАВЛЕНИЯ ---

    if (info.installMethod != "script") return false;

    fs::path installScript = scriptSourceDir / "install.sh";
    if (!fs::exists(installScript)) {
        std::cerr << "  -> ❌ ОШИБКА: install.sh не найден в " << scriptSourceDir.string() << std::endl;
        return false;
    }

    // 3. Если нигде не нашли — запускаем сборку "с нуля".
    std::cout << "  -> [BUILD] Собранный пакет не найден. Запуск скриптов установки..." << std::endl;

    std::string envVars = "DEPENDENCY_INSTALL_FOLDER_NAME=" + DEPENDENCY_INSTALL_FOLDER_NAME + " PKG_VERSION=" + info.version + " THIRD_PARTY_DEPS_SOURCES_DIR=" + G_USER_RELATIVE_ThirdPartyDependencySources_ROOT.string();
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

    std::cout << "  -> ✅ Установка и сборка завершены. Создание маркера..." << std::endl;
    try {
        std::ofstream success_marker(FINAL_INSTALL_DIR / ".wpn_success");
        success_marker << "version: " << info.version << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "  -> ⚠️ ВНИМАНИЕ: Не удалось создать маркер .wpn_success. Кэш может быть недействительным." << std::endl;
    }

    createSourcePackageSymlink(info);

    return true;
}

bool installGitClone(const PackageInfo& info) {
    std::cout << "  -> Применяется стратегия GIT_CLONE." << std::endl;

    std::string versionedName = info.name + "@" + info.version;
    fs::path installPath = G_USER_RELATIVE_DependencySources_ROOT / versionedName;

    // --- НАЧАЛО ИЗМЕНЕНИЯ: Проверяем кэш ---
    if (fs::exists(installPath)) {
        std::cout << "  -> [CACHE] Найдены исходники в " << installPath.string() << ". Пропускаем git clone." << std::endl;
    } else {
        std::cout << "  -> [NETWORK] Исходники не найдены в кэше. Загрузка из сети..." << std::endl;
        std::string cmd = "git clone " + info.url + " " + installPath.string();
        if (!executeCommand(cmd)) {
            return false; // Если клонирование не удалось, выходим
        }
    }
    // --- КОНЕЦ ИЗМЕНЕНИЯ ---

    // <<< НОВОЕ: Создаем маркер успеха >>>
    try {
        std::ofstream success_marker(installPath / ".wpn_success");
        success_marker << "version: " << info.version << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "  -> ⚠️ ВНИМАНИЕ: Не удалось создать маркер .wpn_success. Кэш может быть недействительным." << std::endl;
    }
    // <<< КОНЕЦ ИЗМЕНЕНИЯ >>>

    // Создаем символическую ссылку в любом случае (из кэша или после загрузки)
    fs::path symlinkPath = PROJECT_ROOT_DIR / DEPS_ROOT_DIR / versionedName;
    try {
        if (fs::exists(symlinkPath)) {
            fs::remove_all(symlinkPath);
        }
        fs::create_directories(symlinkPath.parent_path());
        fs::create_directory_symlink(installPath, symlinkPath);
        std::cout << "  -> ✅ Создана символическая ссылка: " << symlinkPath.string() << " -> " << installPath.string() << std::endl;
    } catch (const fs::filesystem_error& e) {
        std::cerr << "  -> ❌ Ошибка при создании символической ссылки: " << e.what() << std::endl;
        return false;
    }

    return true;
}

// ЗАМЕНИТЕ ВСЮ ФУНКЦИЮ installCustomScript
bool installCustomScript(PackageInfo& info) {
    std::cout << "  -> Применяется стратегия CUSTOM_SCRIPT. Поиск скриптов..." << std::endl;

    std::string versionedName = info.name + "@" + info.version;
    fs::path scriptDir = G_USER_RELATIVE_DependencySources_ROOT / versionedName;

    // --- НАЧАЛО КЛЮЧЕВОГО ИЗМЕНЕНИЯ ---
    // Проверяем не просто наличие папки, а наличие папки С МАРКЕРОМ УСПЕХА
    if (fs::exists(scriptDir) && fs::exists(scriptDir / ".wpn_success")) {
        std::cout << "  -> [CACHE] Найдены валидные скрипты установки в " << scriptDir.string() << ". Пропускаем git clone." << std::endl;
    } else {
        // Если папка есть, но маркера нет, - это неполный кэш. Удаляем его.
        if (fs::exists(scriptDir)) {
            std::cout << "  -> [CACHE] ⚠️  Обнаружен неполный кэш скриптов (отсутствует .wpn_success). Удаление..." << std::endl;
            try {
                fs::remove_all(scriptDir);
            } catch (const fs::filesystem_error& e) {
                std::cerr << "  -> [CACHE] ❌ Не удалось удалить неполный кэш: " << e.what() << std::endl;
                return false; // Если не можем очистить, лучше остановиться
            }
        }

        std::cout << "  -> [NETWORK] Скрипты не найдены в кэше. Загрузка из сети..." << std::endl;
        std::string cloneCmd = "git clone --depth 1 " + info.url + " " + scriptDir.string();
        if (!executeCommand(cloneCmd)) {
            // Не удаляем папку, чтобы не качать заново при временной ошибке сети,
            // но на следующем запуске она будет удалена как неполный кэш.
            return false;
        }

        // <<< ГЛАВНОЕ ИСПРАВЛЕНИЕ: Создаем маркер успеха для самих скриптов >>>
        std::cout << "  -> ✅ Скрипты загружены. Создание маркера..." << std::endl;
        try {
            std::ofstream success_marker(scriptDir / ".wpn_success");
            success_marker << "cloned_from: " << info.url << std::endl;
        } catch (const std::exception& e) {
            std::cerr << "  -> ⚠️ ВНИМАНИЕ: Не удалось создать маркер .wpn_success для скриптов. Кэш может быть недействительным." << std::endl;
        }
    }
    // --- КОНЕЦ КЛЮЧЕВОГО ИЗМЕНЕНИЯ ---

    // Запускаем скрипты установки (эта функция уже проверяет, не был ли пакет собран ранее)
    if (!runPackageScripts(info, scriptDir)) {
        return false;
    }

    // Создаем символическую ссылку в .library/.cmake/deps/
    fs::path symlinkPath = PROJECT_ROOT_DIR / DEPS_ROOT_DIR / versionedName;
    try {
        if (fs::exists(symlinkPath)) {
            fs::remove_all(symlinkPath);
        }
        fs::create_directories(symlinkPath.parent_path());
        fs::create_directory_symlink(scriptDir, symlinkPath);
        std::cout << "  -> ✅ Создана символическая ссылка: " << symlinkPath.string() << " -> " << scriptDir.string() << std::endl;
    } catch (const fs::filesystem_error& e) {
        std::cerr << "  -> ❌ Ошибка при создании символической ссылки: " << e.what() << std::endl;
        return false;
    }

    // Определяем тип CMake интеграции
    determineAndSetCMakeIntegration(symlinkPath, info);

    return true;
}

// ЗАМЕНИТЕ ВСЮ ФУНКЦИЮ installLocal
bool installLocal(PackageInfo& info) {
    fs::path srcPath = info.url; // Оригинальный путь, например, /Users/.../Wudgine.Packages/glm

    // Определяем версию из package.json, если нужно
    if (info.version == "auto") {
        auto [localName, localVersion] = readPackageInfoFromManifest(srcPath / PACKAGE_MANIFEST_FILE);
        if (!localVersion.empty()) {
            info.version = localVersion;
            std::cout << "  -> ℹ️  Версия пакета '" << info.name << "' определена из package.json: " << info.version << std::endl;
        } else {
            info.version = "latest";
            std::cout << "  -> ⚠️ ВНИМАНИЕ: Не удалось определить версию пакета '" << info.name << "'. Используется 'latest'." << std::endl;
        }
    }

    std::string versionedName = info.name + "@" + info.version;

    // --- НАЧАЛО НОВОЙ ЛОГИКИ ---

    // 1. Определяем путь к системному кэшу для исходников
    fs::path cachePath = G_USER_RELATIVE_DependencySources_ROOT / versionedName;

    // 2. Проверяем, "закэширован" ли уже наш локальный пакет
    std::cout << "  -> [LOCAL SRC] Проверка системного кэша для локального пакета..." << std::endl;
    if (!fs::exists(cachePath)) {
        // Если нет - "засеиваем" кэш, создавая в нём симлинк на наш исходный пакет
        std::cout << "  -> [LOCAL SRC] Пакет не в кэше. Создание симлинка в системный кэш..." << std::endl;
        try {
            fs::create_directories(cachePath.parent_path());
            fs::create_directory_symlink(srcPath, cachePath);
            std::cout << "  -> ✅ Кэш обновлен: " << cachePath.string() << " -> " << srcPath.string() << std::endl;
        } catch (const fs::filesystem_error& e) {
            std::cerr << "  -> ❌ Ошибка при кэшировании локального пакета: " << e.what() << std::endl;
            return false;
        }
    } else {
        std::cout << "  -> [LOCAL SRC] ✅ Локальный пакет уже находится в системном кэше." << std::endl;
    }

    // 3. Теперь, как и для всех остальных типов установки, создаем симлинк ИЗ КЭША В ПРОЕКТ
    fs::path projectSymlinkPath = PROJECT_ROOT_DIR / DEPS_ROOT_DIR / versionedName;
    std::cout << "  -> Создание симлинка из системного кэша в проект..." << std::endl;
    try {
        if (fs::exists(projectSymlinkPath)) {
            fs::remove_all(projectSymlinkPath);
        }
        fs::create_directories(projectSymlinkPath.parent_path());
        // ВАЖНО: ссылка создается на cachePath, а не на исходный srcPath
        fs::create_directory_symlink(cachePath, projectSymlinkPath);
        std::cout << "  -> ✅ Ссылка создана: " << projectSymlinkPath.string() << " -> " << cachePath.string() << std::endl;
    } catch (const fs::filesystem_error& e) {
        std::cerr << "  -> ❌ Ошибка при создании симлинка в проект: " << e.what() << std::endl;
        return false;
    }

    // --- КОНЕЦ НОВОЙ ЛОГИКИ ---

    determineAndSetCMakeIntegration(srcPath, info); // Определяем интеграцию по-прежнему по исходному пути

    return true;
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

Dependencies readPackagesFile(const fs::path& projectPath) {
    const fs::path& packagesFilePath = projectPath / "packages.json";
    std::ifstream file(packagesFilePath);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл: " + projectPath.string());
    }
    if (file.peek() == std::ifstream::traits_type::eof()) {
        std::cout << "  -> ⚠️ ВНИМАНИЕ: Файл " << projectPath.string() << " пуст. Зависимости не найдены." << std::endl;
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
                    info.url = fs::canonical(projectPath / relativePath).string();
                    // Для локальных пакетов версия берется из package.json самого пакета
                    info.version = "auto";
                } else if (valueStr.rfind("http", 0) == 0 || valueStr.rfind("git", 0) == 0) {
                    info.strategy = InstallStrategy::GIT_URL_EXPLICIT;
                    info.url = valueStr;
                    // Для Git URL версия по умолчанию "auto" (последняя версия)
                    info.version = "auto";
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
        throw std::runtime_error("Ошибка парсинга JSON в " + projectPath.string() + ": " + std::string(e.what()));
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
    // Создаем имя с версией
    std::string versionedName = info.name + "@" + info.version;
    fs::path symlinkPath = PROJECT_ROOT_DIR / DEPS_ROOT_DIR / versionedName;

    // Проверяем, существует ли уже символическая ссылка
    if (fs::exists(symlinkPath) && !fs::is_empty(symlinkPath)) {
        std::cout << "  -> Пакет уже установлен. Чтение его зависимостей..." << std::endl;
        fs::path dependencyManifestBasePath;
        if (info.strategy == InstallStrategy::LOCAL_PATH) {
            dependencyManifestBasePath = fs::path(info.url).parent_path();
            determineAndSetCMakeIntegration(fs::path(info.url), info);
        } else {
            dependencyManifestBasePath = symlinkPath;
            determineAndSetCMakeIntegration(symlinkPath, info);
        }
        readManifestData(symlinkPath, info, dependencyManifestBasePath);
        return true;
    }

    bool success = false;
    switch (info.strategy) {
        case InstallStrategy::GIT_URL_EXPLICIT: {
            // Обработка версии "auto" для всех Git URL пакетов
            if (info.version == "auto" || info.version == "*" || info.version == "latest") {
                std::cout << "  -> [GIT] Версия 'auto'. Попытка клонировать ветку 'main'..." << std::endl;
                info.version = "latest"; // Устанавливаем версию перед клонированием
            }
            success = installGitClone(info);
            if (success) determineAndSetCMakeIntegration(symlinkPath, info);
            break;
        }
        case InstallStrategy::LOCAL_PATH:
            success = installLocal(info);
            if (success) {
                readManifestData(fs::path(info.url), info, fs::path(info.url).parent_path());
                // Запускаем скрипты, только если в манифесте явно указано "script"
                if (!info.installMethod.empty()) {
                    std::cout << "  -> Локальный пакет требует запуска скриптов..." << std::endl;
                    success = runPackageScripts(info, fs::path(info.url));
                }
            }
            break;
        case InstallStrategy::CUSTOM_SCRIPT:
            success = installCustomScript(info);
            if (success) determineAndSetCMakeIntegration(symlinkPath, info);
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
            dependencyManifestBasePath = symlinkPath;
        }
        readManifestData(symlinkPath, info, dependencyManifestBasePath);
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


// ЗАМЕНИТЕ ВСЮ ФУНКЦИЮ runInstallCommand
void runInstallCommand() {
    std::cout << "=== Запуск команды 'install' ===" << std::endl;
    std::cout << "Корневой каталог проекта: " << PROJECT_ROOT_DIR.string() << std::endl;

    bool sudoTimerStarted = false; // Флаг для отслеживания, запущен ли таймер

    try {
        Dependencies dependencies = readPackagesFile(PROJECT_ROOT_DIR);

// --- НАЧАЛО НОВОЙ ЛОГИКИ: ПРЕДВАРИТЕЛЬНАЯ ПРОВЕРКА ---
        {
            std::cout << "\n--- Анализ необходимости прав администратора... ---" << std::endl;
            bool adminRightsNeeded = false;

            std::vector<std::string> checkQueue;
            for (const auto& pair : dependencies) {
                checkQueue.push_back(pair.first);
            }
            std::map<std::string, PackageInfo> fullTree = dependencies;

            size_t head = 0;
            while(head < checkQueue.size() && !adminRightsNeeded) {
                std::string currentName = checkQueue[head++];
                PackageInfo info = fullTree.at(currentName);

                // Определяем, нужно ли устанавливать/пересобирать пакет
                std::string tempVersion = (info.version == "auto" || info.version == "*") ? "latest" : info.version;
                fs::path mainSymlink = PROJECT_ROOT_DIR / DEPS_ROOT_DIR / (info.name + "@" + tempVersion);

                bool needsAction = !fs::exists(mainSymlink);

                // Чтобы узнать, нужна ли пересборка, нам НУЖНО прочитать manifest.
                // Ищем его локально.
                fs::path manifestSourcePath;
                fs::path localRepoPath = findPackageInLocalRepositories(info.name, info.version);
                if (!localRepoPath.empty()) {
                    manifestSourcePath = localRepoPath;
                } else if (fs::exists(mainSymlink)) {
                    manifestSourcePath = mainSymlink;
                } else {
                    manifestSourcePath = findPackageInSystemCache(info.name, tempVersion, CacheSearchType::MAIN_ONLY);
                }

                if (!manifestSourcePath.empty()) {
                    readManifestData(manifestSourcePath, info, manifestSourcePath.parent_path());
                } else if (info.strategy == InstallStrategy::CUSTOM_SCRIPT) {
                    fetchRemoteManifestInfo(info); // Идем в сеть, если нужно
                }

                // Теперь, зная info.installMethod, проверяем, не нужна ли пересборка
                if (!needsAction && info.installMethod == "script") {
                    fs::path installSymlink = PROJECT_ROOT_DIR / DEPS_ROOT_DIR / (info.name + ".install@" + tempVersion);
                    if (!fs::exists(installSymlink)) {
                        needsAction = true;
                    }
                }

                // Если пакет требует действия и админских прав, выставляем флаг
                if (needsAction && info.requiresAdmin) {
                    std::cout << "  -> ℹ️  Пакет '" << info.name << "' требует установки/пересборки и прав администратора." << std::endl;
                    adminRightsNeeded = true;
                }

                // Добавляем дочерние зависимости в очередь (если они еще не там)
                 for (const auto& [dep_name, dep_value] : info.internalDependencies) {
                    if (fullTree.find(dep_name) == fullTree.end()) {
                        fullTree[dep_name] = createConventionPackageInfo(dep_name, dep_value);
                        checkQueue.push_back(dep_name);
                    }
                }
            }

            if (adminRightsNeeded) {
                if (startSudoTimer()) {
                    sudoTimerStarted = true;
                } else {
                    throw std::runtime_error("Не удалось получить права администратора.");
                }
            } else {
                std::cout << "  -> ✅ Права администратора не требуются." << std::endl;
            }
        }
        // --- КОНЕЦ НОВОЙ ЛОГИКИ ---

        // Основной цикл установки (остается почти без изменений)
        std::vector<std::string> work_queue;
        for (const auto& pair : dependencies) {
            work_queue.push_back(pair.first);
        }

        std::cout << "\n--- Начало разрешения дерева зависимостей ---" << std::endl;
        size_t head = 0;
        bool allSuccessful = true;

        while (head < work_queue.size()) {
            // ... (весь ваш существующий код внутри while остается здесь) ...
            std::string current_name = work_queue[head++];
            PackageInfo& info = dependencies.at(current_name);

            std::string tempVersion = info.version;
            if (tempVersion == "auto" || tempVersion == "*" || tempVersion == "latest") {
                tempVersion = "latest";
            }
            std::string versionedName = info.name + "@" + tempVersion;
            fs::path symlinkPath = PROJECT_ROOT_DIR / DEPS_ROOT_DIR / versionedName;

            bool needsInstall = true;

            // 1. Проверяем, есть ли симлинк основного пакета уже в проекте
            if (fs::exists(symlinkPath) && !fs::is_empty(symlinkPath)) {
                std::cout << "  -> [PROJECT] Пакет '" << current_name << "' уже установлен в проекте." << std::endl;
                installPackage(info); // Читаем manifest, чтобы узнать installMethod
                needsInstall = false;

                if (!info.installMethod.empty()) {
                    fs::path cachedSourcePath = findPackageInSystemCache(info.name, tempVersion, CacheSearchType::SOURCE_ONLY);
                    if (cachedSourcePath.empty()) {
                        std::cout << "  -> [REBUILD] ⚠️  Артефакт сборки (.install) отсутствует." << std::endl;
                            std::cout << "  -> [REBUILD] ⚠️  Запуск пересборки..." << std::endl;
                            try {
                                fs::path scriptDir = fs::read_symlink(symlinkPath);
                                if (!runPackageScripts(info, scriptDir)) {
                                    throw std::runtime_error("Не удалось выполнить пересборку пакета " + info.name);
                                }
                            } catch (const fs::filesystem_error& e) {
                                throw std::runtime_error("Не удалось прочитать симлинк для пересборки: " + std::string(e.what()));
                            }
                    }
                }
            }

            // 2. Если в проекте нет, ищем в системном кэше
            if (needsInstall) {
                fs::path cachedPath = findPackageInSystemCache(info.name, tempVersion, CacheSearchType::MAIN_ONLY);
                if (!cachedPath.empty()) {
                    std::cout << "  -> Восстановление основного пакета из системного кэша..." << std::endl;
                    try {
                        fs::create_directories(symlinkPath.parent_path());
                        fs::create_directory_symlink(cachedPath, symlinkPath);
                        std::cout << "  -> ✅ Символическая ссылка успешно создана из кэша." << std::endl;
                        determineAndSetCMakeIntegration(cachedPath, info);
                        readManifestData(cachedPath, info, cachedPath.parent_path());
                        needsInstall = false;
                    } catch (const fs::filesystem_error& e) {
                         std::cerr << "  -> ❌ Ошибка при создании симлинка из системного кэша: " << e.what() << std::endl;
                    }
                }
            }

            // 3. Если флаг все еще true, значит пакет нужно установить "с нуля"
            if (needsInstall) {
                if (info.strategy == InstallStrategy::CUSTOM_SCRIPT && info.isConventionGenerated) {
                    fs::path localPath = findPackageInLocalRepositories(info.name, info.version);
                    if (!localPath.empty()) {
                        info.strategy = InstallStrategy::LOCAL_PATH;
                        info.url = localPath.string();
                        info.version = readPackageInfoFromManifest(localPath / PACKAGE_MANIFEST_FILE).second;
                        info.isConventionGenerated = false;
                    }
                }
                if (info.isConventionGenerated) {
                    finalizeConventionStrategy(info);
                }
                if (!installPackage(info)) {
                    std::cerr << "\n  -> ❌ КРИТИЧЕСКАЯ ОШИБКА: Установка пакета '" << current_name << "' не удалась. Аварийное завершение." << std::endl;
                    if (sudoTimerStarted) stopSudoTimer();
                    cleanupTempScripts();
                    exit(1);
                }
            }

            if (!info.installMethod.empty()) {
                ensureSourcePackageSymlink(info);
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

        if (sudoTimerStarted) {
            stopSudoTimer();
        }

    } catch (const std::exception& e) {
        std::cerr << "\n❌ КРИТИЧЕСКАЯ ОШИБКА: " << e.what() << std::endl;
        // Проверяем, был ли запущен таймер, перед тем как его останавливать
        if (sudoTimerStarted) {
            stopSudoTimer();
        }
        cleanupTempScripts();
        exit(1);
    }

    cleanupTempScripts();
    std::cout << "===============================" << std::endl;
}

// --- 6. MAIN ---
int main(int argc, char* argv[]) {
    std::cout << "--- main lol ---\n";

    PROJECT_ROOT_DIR = fs::current_path();
    try {
        // <<< Вызываем инициализацию путей в самом начале >>>
        initializeLocalRepositories();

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
        if (argc > 2) PROJECT_ROOT_DIR = argv[2];
        runInstallCommand();
    } else {
        std::cerr << "❌ Ошибка: Неизвестная команда '" << command << "'.\n";
        return 1;
    }
    return 0;
}