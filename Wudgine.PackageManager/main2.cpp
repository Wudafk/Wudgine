#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <sstream> // Для использования std::quoted
#include <cstdio>  // Для std::remove (удаление временного файла)

// ⚠️ ЗАВИСИМОСТЬ: Здесь должна быть подключена библиотека nlohmann/json
#include "nlohmann/json.hpp"

using json = nlohmann::json;
namespace fs = std::filesystem;

// --- 1. ОПРЕДЕЛЕНИЯ ТИПОВ И КОНСТАНТ ---

// 1.1. Стратегии установки
enum class InstallStrategy {
    UNKNOWN,
    GIT_URL_EXPLICIT,       // Явный Git URL (e.g., "https://...") - Простое клонирование
    LOCAL_PATH,             // Локальный путь (e.g., "file:../...") - Требует проверки метаданных
    CUSTOM_SCRIPT           // Запуск скриптов (для удаленных репозиториев по конвенции или явных URL со скриптами)
};

// 1.2. Информация о пакете
struct PackageInfo {
    std::string name;
    std::string version;
    std::string url;        // Полный URL или путь для скачивания/копирования
    InstallStrategy strategy = InstallStrategy::UNKNOWN;

    // Флаг, установленный после проверки метаданных локального пакета
    bool requiresScripts = false;

    // НОВОЕ ПОЛЕ: Указывает, что URL был сгенерирован автоматически по конвенции
    bool isConventionGenerated = false;

    PackageInfo() = default;
};

// 1.3. Конвенция для репозиториев скриптов
const std::string BASE_SCRIPT_REPO_URL = "https://github.com/wudgine-packages/";

using Dependencies = std::map<std::string, PackageInfo>;

// Абсолютный путь к корню проекта (устанавливается в main)
fs::path PROJECT_ROOT_DIR = fs::current_path(); // Инициализируем здесь, будет перезаписано в main

// Пути к ключевым папкам (относительные к корню проекта или его подкаталогам)
const std::string LIBRARY_ROOT_DIR = ".library";
const std::string DEPS_ROOT_DIR = LIBRARY_ROOT_DIR + "/deps";
const std::string TMP_SCRIPTS_DIR = LIBRARY_ROOT_DIR + "/.tmp_pkg_scripts";
const std::string PACKAGE_MANIFEST_FILE = "package.json"; // Имя файла метаданных пакета


// --- 2. ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ---

/**
 * @brief Выполняет команду в системной оболочке.
 */
bool executeCommand(const std::string& command) {
    std::cout << "  [CMD] " << command << std::endl;
    // Используем "> /dev/null 2>&1" для подавления вывода curl/git, если они не критичны.
    // Но для отладки оставим полный вывод.
    int result = std::system(command.c_str());
    if (result != 0) {
        std::cerr << "  -> ❌ ОШИБКА: Команда завершилась с кодом: " << result << std::endl;
        return false;
    }
    return true;
}

/**
 * @brief Читает версию пакета из его локального package.json.
 * @param packagePath Абсолютный путь к корневому каталогу локального пакета.
 * @return Строка версии или пустая строка, если не найдено.
 */
std::string readPackageVersionFromManifest(const fs::path& packagePath) {
    fs::path manifestPath = packagePath / PACKAGE_MANIFEST_FILE;

    if (!fs::exists(manifestPath)) {
        return "";
    }

    try {
        std::ifstream file(manifestPath);
        if (!file.is_open()) {
            return "";
        }

        json data = json::parse(file);

        if (data.contains("version") && data["version"].is_string()) {
            return data["version"].get<std::string>();
        }

    } catch (const json::exception& e) {
        std::cerr << "  -> ⚠️ ВНИМАНИЕ: Ошибка парсинга версии в " << packagePath.string() << ": " << e.what() << std::endl;
    }
    return "";
}

/**
 * @brief Проверяет локальный каталог пакета на наличие флага запуска скриптов.
 * @param packagePath Абсолютный путь к корневому каталогу локального пакета.
 * @return true, если в package.json найден "has_install_scripts": true или "is_installer": true.
 */
bool checkLocalPackageForScripts(const fs::path& packagePath) {
    fs::path manifestPath = packagePath / PACKAGE_MANIFEST_FILE;

    if (!fs::exists(manifestPath)) {
        return false; // Нет манифеста, значит это простое копирование
    }

    try {
        std::ifstream file(manifestPath);
        if (!file.is_open()) {
            return false;
        }

        json data = json::parse(file);

        // Проверяем наличие флага "has_install_scripts" или "is_installer" (для обратной совместимости)
        if (data.contains("has_install_scripts") && data["has_install_scripts"].is_boolean()) {
            return data["has_install_scripts"].get<bool>();
        }
        if (data.contains("is_installer") && data["is_installer"].is_boolean()) {
            return data["is_installer"].get<bool>();
        }

    } catch (const json::exception& e) {
        std::cerr << "  -> ⚠️ ВНИМАНИЕ: Ошибка парсинга package.json в " << packagePath.string() << ": " << e.what() << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "  -> ⚠️ ВНИМАНИЕ: Ошибка чтения package.json: " << e.what() << std::endl;
    }

    return false;
}

/**
 * @brief Пытается загрузить и проверить удаленный package.json на наличие скриптов.
 * * @param info Информация о пакете, установленном по конвенции.
 * @return true, если найден "has_install_scripts": true.
 */
bool fetchAndCheckRemoteManifest(const PackageInfo& info) {
    // 1. Формирование RAW URL для запроса
    // Мы предполагаем, что манифест находится в ветке "main" или "master" или в ветке, соответствующей версии.
    // Самый надежный вариант для скриптового репозитория - проверить "main" или "master".
    // В данном случае, так как это пакеты wudgine, будем придерживаться ветки "main" для проверки метаданных скрипта.

    // Преобразуем Git URL (https://github.com/org/repo.git) в Raw Content URL (https://raw.githubusercontent.com/org/repo/main/)
    std::string rawUrl = info.url;
    // 1.1. Удаляем ".git" в конце
    if (rawUrl.size() > 4 && rawUrl.substr(rawUrl.size() - 4) == ".git") {
        rawUrl.resize(rawUrl.size() - 4);
    }
    // 1.2. Заменяем "github.com" на "raw.githubusercontent.com"
    size_t ghPos = rawUrl.find("github.com");
    if (ghPos != std::string::npos) {
        rawUrl.replace(ghPos, 10, "raw.githubusercontent.com");
    }
    // 1.3. Добавляем ветку по умолчанию (main) и путь к файлу
    rawUrl += "/main/" + PACKAGE_MANIFEST_FILE;

    std::cout << "  -> [CHECK] Проверка удаленного манифеста: " << rawUrl << std::endl;

    // 2. Скачивание файла с помощью curl в временный файл
    fs::path tempFile = PROJECT_ROOT_DIR / LIBRARY_ROOT_DIR / "temp_remote_manifest.json";

    // Используем -s (silent), -S (show error), -L (follow redirects)
    // -f (fail fast on http error)
    std::string curlCmd = "curl -sS -L -f \"" + rawUrl + "\" -o \"" + tempFile.string() + "\"";

    // Запускаем команду. Если curl завершится с ошибкой (например, 404 Not Found),
    // значит, файла не существует в ветке 'main' или доступа нет.
    if (!executeCommand(curlCmd)) {
        std::cout << "  -> [CHECK] Удаленный манифест не найден (curl вернул ошибку). Предполагаем, что скриптов нет." << std::endl;
        if (fs::exists(tempFile)) fs::remove(tempFile);
        return false;
    }

    // 3. Парсинг и проверка JSON
    bool hasScripts = false;
    try {
        std::ifstream file(tempFile);
        if (file.is_open()) {
            json data = json::parse(file);
            if (data.contains("has_install_scripts") && data["has_install_scripts"].is_boolean()) {
                hasScripts = data["has_install_scripts"].get<bool>();
            }
            if (!hasScripts && data.contains("is_installer") && data["is_installer"].is_boolean()) {
                 hasScripts = data["is_installer"].get<bool>(); // Проверка на is_installer для обратной совместимости
            }
        }
    } catch (const json::exception& e) {
        std::cerr << "  -> [CHECK] ⚠️ Ошибка парсинга удаленного JSON: " << e.what() << ". Предполагаем, что скриптов нет." << std::endl;
        hasScripts = false;
    } catch (const std::exception& e) {
         std::cerr << "  -> [CHECK] ⚠️ Ошибка при чтении файла: " << e.what() << ". Предполагаем, что скриптов нет." << std::endl;
         hasScripts = false;
    }

    // 4. Очистка
    if (fs::exists(tempFile)) {
        fs::remove(tempFile);
    }

    if (hasScripts) {
        std::cout << "  -> [CHECK] ✅ Найден флаг 'has_install_scripts: true'. Будет использована стратегия CUSTOM_SCRIPT." << std::endl;
    } else {
        std::cout << "  -> [CHECK] ❌ Флаг 'has_install_scripts: true' не найден. Будет использована стратегия GIT_URL_EXPLICIT." << std::endl;
    }

    return hasScripts;
}


/**
 * @brief Выполняет установку через скрипты (для удаленных репозиториев или локальных установщиков).
 */
bool installCustomScript(const PackageInfo& info) {
    std::cout << "  -> Применяется стратегия CUSTOM_SCRIPT. Загрузка скриптов..." << std::endl;

    fs::path tmpCloneDir = PROJECT_ROOT_DIR / TMP_SCRIPTS_DIR / info.name;
    fs::path scriptSourceDir;
    bool needsCleanup = false;

    // 1. ОПРЕДЕЛЕНИЕ ИСТОЧНИКА СКРИПТОВ: Локальный путь ИЛИ удаленный Git URL

    if (info.requiresScripts) {
        // Локальный путь (requiresScripts == true только для LOCAL_PATH)
        std::cout << "  -> Источник: Локальный каталог скриптов (по метаданным). Клонирование пропущено." << std::endl;
        scriptSourceDir = info.url;
    } else {
        // Удаленный Git URL (из конвенции или явный URL, требующий скриптов)
        std::cout << "  -> Источник: Удаленный Git URL. Клонирование..." << std::endl;

        scriptSourceDir = tmpCloneDir;
        needsCleanup = true;

        // --- КЛОНИРОВАНИЕ РЕПОЗИТОРИЯ СКРИПТОВ ---

        // Для пакетов-установщиков (CUSTOM_SCRIPT) всегда клонируем HEAD (ветку по умолчанию).
        // Версия передается только в скрипт PKG_VERSION.

        std::string cloneBranch = ""; // Всегда пустая строка для клонирования HEAD
        std::string cloneUrl = info.url;

        if (!info.version.empty()) {
             std::cout << "  -> Обнаружена версия '" << info.version << "'. Передается только в скрипт PKG_VERSION. Клонируем ветку по умолчанию (HEAD)." << std::endl;
        } else {
            std::cout << "  -> Клонируем ветку по умолчанию (HEAD)." << std::endl;
        }

        try {
            fs::create_directories(tmpCloneDir);
        } catch (const fs::filesystem_error& e) {
            std::cerr << "  -> ❌ ОШИБКА: Не удалось создать временный каталог: " << e.what() << std::endl;
            return false;
        }

        // Клонируем HEAD/main
        std::string cloneCmd = "git clone " + cloneBranch + " --depth 1 " + cloneUrl + " " + tmpCloneDir.string();
        if (!executeCommand(cloneCmd)) {
            std::cerr << "  -> ❌ ОШИБКА: Не удалось клонировать репозиторий скриптов из " << info.url << std::endl;
            if (needsCleanup) fs::remove_all(tmpCloneDir);
            return false;
        }
    }


    // --- 2. ЗАПУСК СКРИПТОВ И КОПИРОВАНИЕ ---
    fs::path installScript = scriptSourceDir / "install.sh";
    fs::path buildScript = scriptSourceDir / "build.sh";
    fs::path includeCmakeFile = scriptSourceDir / "include.cmake";

    std::string projectRootEnv = "WUDGINE_ROOT=" + (PROJECT_ROOT_DIR / LIBRARY_ROOT_DIR).string();
    std::string depsDirEnv = "DEPS_DIR=" + (PROJECT_ROOT_DIR / DEPS_ROOT_DIR).string();
    // PKG_VERSION теперь заполнен, даже если это локальный установщик
    std::string versionEnv = "PKG_VERSION=" + info.version;

    // Формируем общие переменные окружения, разделяя их одиночным пробелом
    std::string envVars = projectRootEnv + " " + depsDirEnv + " " + versionEnv;

    // Используем `quoted` для пути к скрипту, чтобы избежать проблем с пробелами в путях
    std::string quotedInstallScript = "\"" + installScript.string() + "\"";
    std::string quotedBuildScript = "\"" + buildScript.string() + "\"";


    if (!fs::exists(installScript)) {
        std::cerr << "  -> ❌ ОШИБКА: install.sh не найден в источнике скриптов: " << scriptSourceDir.string() << std::endl;
        if (needsCleanup) fs::remove_all(tmpCloneDir);
        return false;
    }

    // Шаг 1: install.sh
    std::cout << "  -> Шаг 1: Запуск install.sh" << std::endl;
    // Команда: [Переменные] [Пробел] [Путь к скрипту в кавычках]
    std::string installCmd = envVars + " " + quotedInstallScript;
    if (!executeCommand(installCmd)) {
        if (needsCleanup) fs::remove_all(tmpCloneDir);
        return false;
    }

    // Шаг 2: build.sh (опционально)
    if (fs::exists(buildScript)) {
        std::cout << "  -> Шаг 2: Запуск build.sh" << std::endl;
        std::string buildCmd = envVars + " " + quotedBuildScript;
        if (!executeCommand(buildCmd)) {
            if (needsCleanup) fs::remove_all(tmpCloneDir);
            return false;
        }
    }

    // Шаг 2.5. КОПИРОВАНИЕ ИНТЕГРАЦИОННЫХ ФАЙЛОВ
    if (fs::exists(includeCmakeFile)) {
        fs::path destDir = PROJECT_ROOT_DIR / DEPS_ROOT_DIR / info.name;
        fs::path destPath = destDir / "include.cmake";

        try {
            fs::create_directories(destDir);
            fs::copy(includeCmakeFile, destPath, fs::copy_options::overwrite_existing);
            std::cout << "  -> Файл интеграции include.cmake успешно скопирован в " << destPath.string() << std::endl;
        } catch (const fs::filesystem_error& e) {
            std::cerr << "  -> ❌ ОШИБКА: Не удалось скопировать include.cmake: " << e.what() << std::endl;
            if (needsCleanup) fs::remove_all(tmpCloneDir);
            return false;
        }
    }

    // --- 3. ОЧИСТКА ---
    if (needsCleanup) {
        std::cout << "  -> Очистка временных скриптов..." << std::endl;
        fs::remove_all(tmpCloneDir);
    }

    return true;
}

/**
 * @brief Обрабатывает локальные пути. Копирует ИЛИ вызывает скрипты, если пакет является "установщиком" (по метаданным).
 */
bool installLocal(PackageInfo& info) {
    fs::path srcPath = info.url;
    fs::path destPath = PROJECT_ROOT_DIR / DEPS_ROOT_DIR / info.name;

    // 1. ПРОВЕРКА МЕТАДАННЫХ
    if (checkLocalPackageForScripts(srcPath)) {
        // Локальный пакет является установщиком и требует запуска скриптов.
        std::cout << "  -> Применяется стратегия LOCAL_PATH, но найден манифест установщика." << std::endl;
        info.requiresScripts = true;

        // --- Чтение версии из локального package.json ---
        info.version = readPackageVersionFromManifest(srcPath);
        std::cout << "  -> Обнаружена версия пакета: " << (info.version.empty() ? "(нет)" : info.version) << std::endl;

        // Переходим к логике запуска скриптов
        return installCustomScript(info);
    }

    // 2. ПРОСТОЕ КОПИРОВАНИЕ (Default LOCAL_PATH)
    std::cout << "  -> Применяется стратегия LOCAL_PATH (простое копирование)." << std::endl;
    try {
        if (fs::exists(destPath)) {
            fs::remove_all(destPath);
        }

        // Необходимо создать целевой каталог для копирования, если он не существует.
        fs::create_directories(destPath.parent_path());

        // Используем `skip_existing` для предотвращения ошибок, хотя мы уже удалили каталог
        fs::copy(srcPath, destPath, fs::copy_options::recursive | fs::copy_options::skip_existing);
        std::cout << "  -> Успешно скопировано из " << srcPath.string() << " в " << destPath.string() << std::endl;
        return true;
    } catch (const fs::filesystem_error& e) {
        std::cerr << "  -> ❌ Ошибка файловой системы при копировании: " << e.what() << std::endl;
        return false;
    }
}


// --- 4. ПАРСИНГ МАНИФЕСТА И ДИСПЕТЧЕР ---

/**
 * @brief Читает файл packages.json, извлекает зависимости и определяет стратегию.
 */
Dependencies readPackagesFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл: " + path);
    }

    try {
        json data = json::parse(file);
        Dependencies deps;

        if (data.contains("dependencies") && data["dependencies"].is_object()) {
            for (auto& [name, value] : data["dependencies"].items()) {
                if (!value.is_string()) continue;

                PackageInfo info;
                info.name = name;
                std::string valueStr = value.get<std::string>();

                // 1. Проверка на ЛОКАЛЬНЫЙ ПУТЬ (file:)
                if (valueStr.rfind("file:", 0) == 0) {
                    std::cout << "  -> Пакет '" << name << "' (локальный путь) использует стратегию LOCAL_PATH." << std::endl;
                    info.strategy = InstallStrategy::LOCAL_PATH;
                    info.url = valueStr.substr(5); // Длина "file:" - 5
                    info.version = "";
                }
                // 2. Проверка на EXPLICIT URL (http/git)
                else if (valueStr.rfind("http", 0) == 0 || valueStr.rfind("git", 0) == 0) {

                    // Если URL соответствует конвенции скриптового реестра
                    if (valueStr.find(BASE_SCRIPT_REPO_URL) != std::string::npos) {

                        info.strategy = InstallStrategy::CUSTOM_SCRIPT;
                        info.version = "";
                        info.url = valueStr;

                        // Обработка версии через @ в URL (например, https://.../repo@1.0.0)
                        size_t atPos = valueStr.find('@');

                        if (atPos != std::string::npos) {
                            // URL содержит @version, разделяем
                            info.url = valueStr.substr(0, atPos);
                            info.version = valueStr.substr(atPos + 1);
                            // Явный URL, даже если соответствует конвенции, считается CUSTOM_SCRIPT по требованию скриптов
                            std::cout << "  -> Пакет '" << name << "' (явный URL с @версией) переключен на CUSTOM_SCRIPT. Версия для скрипта: " << info.version << std::endl;
                        } else {
                            std::cout << "  -> Пакет '" << name << "' (явный URL) переключен на CUSTOM_SCRIPT." << std::endl;
                        }

                    } else {
                        // Обычный прямой Git-клон, не требующий скриптов
                        info.strategy = InstallStrategy::GIT_URL_EXPLICIT;
                        info.url = valueStr;
                        info.version = "";
                    }
                }
                // 3. КОНВЕНЦИЯ: FALLBACK на CUSTOM_SCRIPT (Сложные пакеты, указана только версия)
                else {
                    // Пакет указан только по версии ("3.12.0")
                    std::cout << "  -> Пакет '" << name << "' обрабатывается по конвенции CUSTOM_SCRIPT (будет удаленно проверен манифест)." << std::endl;
                    info.strategy = InstallStrategy::CUSTOM_SCRIPT;
                    info.version = valueStr;
                    info.url = BASE_SCRIPT_REPO_URL + name + ".git";
                    info.isConventionGenerated = true; // <-- Устанавливаем флаг для конвенции
                }

                deps[name] = info;
            }
        }
        return deps;

    } catch (const json::parse_error& e) {
        throw std::runtime_error("Ошибка парсинга JSON: " + std::string(e.what()));
    }
}

/**
 * @brief Определяет конечную стратегию для пакетов, установленных по конвенции (только по версии).
 * @param info Информация о пакете.
 */
void finalizeConventionStrategy(PackageInfo& info) {
    // Эта логика применяется только к пакетам, установленным по конвенции (только версия)
    if (!info.isConventionGenerated) return;

    // 1. Проверяем удаленный package.json
    if (!fetchAndCheckRemoteManifest(info)) {
        // 2. Если скрипты не найдены, переключаемся на GIT_URL_EXPLICIT
        std::cout << "  -> Переключение стратегии на GIT_URL_EXPLICIT (простой Git-клон)." << std::endl;
        info.strategy = InstallStrategy::GIT_URL_EXPLICIT;

        // Пересобираем URL для прямого клонирования с тегом/веткой версии
        info.url = BASE_SCRIPT_REPO_URL + info.name + ".git";

        // ВАЖНО: Git URL EXPLICIT теперь должен содержать информацию о версии для клонирования
        // Внимание: Не все URL поддерживают синтаксис "url@version"
        // Поэтому мы будем использовать версию как ветку/тег при клонировании
        // (Логика клонирования должна это учесть)
    }
    // Если скрипты найдены, стратегия остается CUSTOM_SCRIPT.
}

// --- 3. ФУНКЦИИ УСТАНОВКИ ПО СТРАТЕГИЯМ ---

bool installGitClone(const PackageInfo& info) {
    std::cout << "  -> Применяется стратегия GIT_CLONE." << std::endl;

    fs::path installPath = PROJECT_ROOT_DIR / DEPS_ROOT_DIR / info.name;
    // Очистка каталога, если он существует (актуально для Git-клонов)
    if (fs::exists(installPath)) {
        fs::remove_all(installPath);
    }
    std::string cmd = "git clone " + info.url + " " + installPath.string();

    return executeCommand(cmd);
}

/**
 * @brief Диспетчер, вызывающий нужную функцию установки.
 */
bool installPackage(PackageInfo& info) {
    std::cout << "\n--- Установка пакета: " << info.name << " ---" << std::endl;

    // Создание корневого каталога зависимостей
    try {
        fs::create_directories(PROJECT_ROOT_DIR / DEPS_ROOT_DIR);
        fs::create_directories(PROJECT_ROOT_DIR / LIBRARY_ROOT_DIR);
    } catch (const fs::filesystem_error& e) {
        std::cerr << "  -> ❌ ОШИБКА: Не удалось создать каталог " << DEPS_ROOT_DIR << ": " << e.what() << std::endl;
        return false;
    }

    // Проверка, существует ли пакет (для не-скриптовых стратегий)
    // NOTE: CUSTOM_SCRIPT всегда выполняется, чтобы обновить пакет, если нужно.
    if (info.strategy != InstallStrategy::CUSTOM_SCRIPT) {
        fs::path installPath = PROJECT_ROOT_DIR / DEPS_ROOT_DIR / info.name;
        if (fs::exists(installPath) && !fs::is_empty(installPath)) {
             std::cout << "  -> Пакет уже установлен в: " << installPath.string() << ". Пропускаем." << std::endl;
             return true;
        }
    }

    // Вызов специализированной функции
    switch (info.strategy) {
        case InstallStrategy::GIT_URL_EXPLICIT: {
            // Если это был пакет по конвенции, используем версию как ветку/тег
            if (info.isConventionGenerated && !info.version.empty()) {
                std::cout << "  -> Применяется стратегия GIT_CLONE с версией/тегом: " << info.version << std::endl;
                fs::path installPath = PROJECT_ROOT_DIR / DEPS_ROOT_DIR / info.name;
                if (fs::exists(installPath)) {
                    fs::remove_all(installPath);
                }
                std::string cmd = "git clone -b " + info.version + " --depth 1 " + info.url + " " + installPath.string();
                return executeCommand(cmd);
            }
            return installGitClone(info);
        }
        case InstallStrategy::LOCAL_PATH:
            // LOCAL_PATH теперь является диспетчером, который может вызвать installCustomScript
            return installLocal(info);
        case InstallStrategy::CUSTOM_SCRIPT:
            return installCustomScript(info);
        case InstallStrategy::UNKNOWN:
        default:
            std::cerr << "  -> ❌ ОШИБКА: Неизвестная стратегия для " << info.name << std::endl;
            return false;
    }
}

// --- 5. ОСНОВНОЙ РАБОЧИЙ ПРОЦЕСС ---

/**
 * @brief Очищает корневой временный каталог скриптов (.library/.tmp_pkg_scripts).
 */
void cleanupTempScripts() {
    fs::path tmpRootDir = PROJECT_ROOT_DIR / TMP_SCRIPTS_DIR;
    if (fs::exists(tmpRootDir)) {
        std::cout << "\n--- Очистка: Удаление временного каталога скриптов (.tmp_pkg_scripts)... ---" << std::endl;
        try {
            fs::remove_all(tmpRootDir);
        } catch (const fs::filesystem_error& e) {
            std::cerr << "  -> ❌ ОШИБКА ОЧИСТКИ: Не удалось удалить " << tmpRootDir.string() << ": " << e.what() << std::endl;
        }
    }
}

void runInstallCommand(const std::string& packagesFilePath) {
    std::cout << "=== Запуск команды 'install' ===" << std::endl;
    std::cout << "Текущая конвенция скриптов: " << BASE_SCRIPT_REPO_URL << "<package_name>.git" << std::endl;
    std::cout << "Корневой каталог проекта: " << PROJECT_ROOT_DIR.string() << std::endl;

    try {
        Dependencies dependencies = readPackagesFile(packagesFilePath);

        bool allSuccessful = true;
        // Передаем ссылку на PackageInfo, так как стратегия может быть изменена
        for (auto& pair : dependencies) {
            PackageInfo& info = pair.second;

            // 🚨 НОВАЯ ЛОГИКА: Определение окончательной стратегии для пакетов по конвенции
            if (info.isConventionGenerated && info.strategy == InstallStrategy::CUSTOM_SCRIPT) {
                finalizeConventionStrategy(info);
            }

            if (!installPackage(info)) {
                std::cerr << "\n  -> ❌ ОШИБКА: Установка пакета '" << pair.first << "' не удалась." << std::endl;
                allSuccessful = false;
            }
        }

        if (allSuccessful) {
            std::cout << "\n✅ Все зависимости успешно установлены." << std::endl;
        } else {
            std::cout << "\n⚠️ Установка завершена с ошибками. Проверьте логи выше." << std::endl;
        }

    } catch (const std::exception& e) {
        std::cerr << "\n❌ КРИТИЧЕСКАЯ ОШИБКА: " << e.what() << std::endl;
        cleanupTempScripts(); // Вызываем очистку перед аварийным выходом
        exit(1);
    }

    // Вызываем очистку после завершения работы (успешной или нет)
    cleanupTempScripts();

    std::cout << "===============================" << std::endl;
}

int main(int argc, char* argv[]) {
    // Получаем и сохраняем абсолютный путь к корню проекта
    PROJECT_ROOT_DIR = fs::current_path();

    // Создаем корневой каталог Wudgine, чтобы временный файл мог быть сохранен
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
        if (argc > 2) packagesPath = argv[2];
        runInstallCommand(packagesPath);
    } else {
        std::cerr << "❌ Ошибка: Неизвестная команда '" << command << "'.\n";
        return 1;
    }
    return 0;
}
