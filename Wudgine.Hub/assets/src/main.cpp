// Wudgine HUB - main.cpp
// A command-line interface for managing Wudgine Engine versions and projects.
// ============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <filesystem>
#include <cstdlib>
#include <fstream>
#include <algorithm>
#include <stdexcept>

#include "include/argsHelper.hpp"

// Third-party library for parsing JSON.
#include "nlohmann/json.hpp"

using json = nlohmann::json;
namespace fs = std::filesystem;

// --- 1. DEFINITIONS, TYPES, AND CONSTANTS ---

// Represents the release channel for an engine version.
enum class ReleaseChannel {
    STABLE,
    BETA,
    ALPHA,
    UNKNOWN
};

// Holds metadata about a single installed version of the Wudgine Engine.
struct EditorVersion {
    std::string versionString; // e.g., "2025.1.2b"
    fs::path installPath;
    ReleaseChannel channel = ReleaseChannel::UNKNOWN;
    bool isDefault = false; // Is this the default version for new projects?
};

// Holds metadata about a user's Wudgine project.
struct ProjectInfo {
    std::string name;
    fs::path projectPath;
    std::string requiredEngineVersion; // The version this project is bound to.
};

// Global paths. In a real app, these would be determined by the OS.
const fs::path HUB_ROOT_DIR = fs::path(getenv("HOME")) / ".wudgine/hub";
const fs::path EDITORS_DIR = HUB_ROOT_DIR / "editors";
const fs::path PROJECTS_FILE = HUB_ROOT_DIR / "projects.json";

// The base URL for downloading new engine versions.
const std::string BASE_DOWNLOAD_URL = "https://wudgine.s3.amazonaws.com/releases/";

// <<< ИЗМЕНЕНИЕ: Имя подкаталога для SDK-инструментов. >>>
const std::string SDK_BIN_DIR_NAME = "sdk/bin";

// --- 2. HELPER AND UTILITY FUNCTIONS ---

// A simple, robust command executor.
bool executeCommand(const std::string& command, const fs::path& working_dir = "") {
    std::string full_command = command;
    if (!working_dir.empty()) {
        // 'cd' needs to be part of the same command execution context.
        // Using 'cd ... && ...' ensures the second command runs in the new directory.
        full_command = "cd \"" + working_dir.string() + "\" && " + command;
    }

    std::cout << "\n-> Executing: " << full_command << std::endl;
    int exit_code = std::system(full_command.c_str());
    if (exit_code != 0) {
        std::cerr << "-> ❌ ERROR: Command failed with exit code: " << exit_code << std::endl;
        return false;
    }
    std::cout << "-> ✅ Success." << std::endl;
    return true;
}


// Converts a string to its lowercase equivalent for case-insensitive commands.
std::string toLower(std::string str) {
    std::transform(str.begin(), str.end(), str.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    return str;
}

// Scans the installation directory to find all installed editor versions.
std::vector<EditorVersion> findInstalledEditors() {
    std::vector<EditorVersion> versions;
    std::cout << "qqq EDITORS_DIR = " << EDITORS_DIR << std::endl;
    std::cout << "2 qqq EDITORS_DIR = " << EDITORS_DIR << std::endl;
    if (!fs::exists(EDITORS_DIR) || !fs::is_directory(EDITORS_DIR)) {
        return versions;
    }

    for (const auto& entry : fs::directory_iterator(EDITORS_DIR)) {
        if (entry.is_directory()) {
            EditorVersion ver;
            ver.versionString = entry.path().filename().string();
            ver.installPath = entry.path();
            // In a real app, you'd read a metadata file inside the folder
            // to determine the channel and other info.
            if (ver.versionString.find('b') != std::string::npos) {
                ver.channel = ReleaseChannel::BETA;
            } else if (ver.versionString.find('a') != std::string::npos) {
                ver.channel = ReleaseChannel::ALPHA;
            } else {
                ver.channel = ReleaseChannel::STABLE;
            }
            versions.push_back(ver);
        }
    }
    // Sort versions for consistent display, perhaps using a proper version comparator.
    std::sort(versions.begin(), versions.end(), [](const EditorVersion& a, const EditorVersion& b){
        return a.versionString > b.versionString; // Newest first
    });
    return versions;
}

// Scans the projects JSON file to find all known projects.
std::vector<ProjectInfo> findTrackedProjects() {
    std::vector<ProjectInfo> projects;
    if (!fs::exists(PROJECTS_FILE)) {
        return projects;
    }
    try {
        std::ifstream file(PROJECTS_FILE);
        json data = json::parse(file);
        for (const auto& item : data["projects"]) {
            ProjectInfo proj;
            proj.name = item.at("name").get<std::string>();
            proj.projectPath = item.at("path").get<std::string>();
            proj.requiredEngineVersion = item.at("version").get<std::string>();
            projects.push_back(proj);
        }
    } catch (const std::exception& e) {
        std::cerr << "⚠️ WARNING: Could not parse projects file: " << e.what() << std::endl;
    }
    return projects;
}

void saveTrackedProjects(const std::vector<ProjectInfo>& projects) {
    json data;
    for (const auto& proj : projects) {
        json item;
        item["name"] = proj.name;
        item["path"] = proj.projectPath.string();
        item["version"] = proj.requiredEngineVersion;
        data["projects"].push_back(item);
    }
    std::ofstream file(PROJECTS_FILE);
    file << data.dump(4); // Pretty-print with 4-space indent
}


// --- 3. COMMAND IMPLEMENTATIONS ---

void runListEditorsCommand() {
    std::cout << "=== Installed Wudgine Editor Versions ===" << std::endl;
    std::cout << "=== Installed Wudgine Editor Versions ===" << std::endl;
    auto editors = findInstalledEditors();
    if (editors.empty()) {
        std::cout << "No versions installed. Use 'whub install <version>' to get started." << std::endl;
        return;
    }
    for (const auto& editor : editors) {
        std::cout << "  - " << editor.versionString
                  << " [at: " << editor.installPath.string() << "]" << std::endl;
    }
    std::cout << "========================================" << std::endl;
}

void runListProjectsCommand() {
    std::cout << "=== Tracked Wudgine Projects ===" << std::endl;
    auto projects = findTrackedProjects();
    if (projects.empty()) {
        std::cout << "No projects found. Use 'whub new <name>' to create one." << std::endl;
        return;
    }
    for (const auto& proj : projects) {
        std::cout << "  - " << proj.name
                  << " (Requires: Wudgine " << proj.requiredEngineVersion << ")"
                  << " [at: " << proj.projectPath.string() << "]" << std::endl;
    }
     std::cout << "===============================" << std::endl;
}

void runInstallCommand(const std::string& version) {
    std::cout << "=== Install Wudgine Editor ===" << std::endl;
    fs::path installDir = EDITORS_DIR / version;
    if (fs::exists(installDir)) {
        std::cout << "ℹ️ Version " << version << " is already installed at " << installDir.string() << std::endl;
        return;
    }

    std::string archiveName = "Wudgine-" + version + "-macOS.tar.gz"; // Platform-specific
    std::string downloadUrl = BASE_DOWNLOAD_URL + version + "/" + archiveName;
    fs::path tempArchivePath = HUB_ROOT_DIR / archiveName;

    // 1. Download
    std::cout << "Downloading from " << downloadUrl << "..." << std::endl;
    std::string curlCmd = "curl -# -L \"" + downloadUrl + "\" -o \"" + tempArchivePath.string() + "\"";
    if (!executeCommand(curlCmd)) {
        std::cerr << "❌ Download failed." << std::endl;
        return;
    }

    // 2. Extract
    std::cout << "Extracting archive..." << std::endl;
    fs::create_directories(installDir);
    std::string tarCmd = "tar -xzf \"" + tempArchivePath.string() + "\" -C \"" + installDir.string() + "\" --strip-components=1";
    if (!executeCommand(tarCmd)) {
        std::cerr << "❌ Extraction failed." << std::endl;
        fs::remove_all(installDir); // Cleanup failed install
    }

    // 3. Cleanup
    fs::remove(tempArchivePath);
    std::cout << "\n✅ Successfully installed Wudgine " << version << "." << std::endl;
    std::cout << "===============================" << std::endl;
}

// <<< ИЗМЕНЕНИЕ: Полностью переработанная команда 'new' >>>
void runNewProjectCommand(const fs::path& projectFolderPath, const std::string& projectName) {
    std::cout << "=== Create New Wudgine Project ===" << std::endl;
    auto editors = findInstalledEditors();
    if (editors.empty()) {
        std::cerr << "❌ Cannot create a project. No editor versions are installed." << std::endl;
        return;
    }

    // 1. Определяем версию движка и пути к SDK
    EditorVersion latestEditor = editors.front(); // Используем последнюю установленную
    std::cout << "Using latest installed editor: " << latestEditor.versionString << std::endl;

    fs::path sdkBinPath = latestEditor.installPath / SDK_BIN_DIR_NAME;
    fs::path wpg_executable = sdkBinPath / "wpg";
    fs::path wpm_executable = sdkBinPath / "wpm";

    if (!fs::exists(wpg_executable) || !fs::exists(wpm_executable)) {
        std::cerr << "❌ CRITICAL: SDK tools (wpg, wpm) not found in " << sdkBinPath.string() << std::endl;
        std::cerr << "The editor installation might be corrupt." << std::endl;
        return;
    }

    fs::path projectPath = projectFolderPath / projectName;
    if (fs::exists(projectPath)) {
        std::cerr << "❌ A directory named '" << projectName << "' already exists here." << std::endl;
        return;
    }

    // 2. Шаг 1: Создание проекта с помощью wpg
    std::cout << "\n--- Step 1: Generating project structure with WPG ---" << std::endl;
    std::string wpg_command = "\"" + wpg_executable.string() + "\" create \"" + projectName + "\" --path=\""+projectFolderPath.string()+"\"";
    if (!executeCommand(wpg_command)) {
        std::cerr << "❌ Project generation failed. Aborting." << std::endl;
        // wpg мог создать частичную директорию, стоит её удалить
        if (fs::exists(projectPath)) {
            fs::remove_all(projectPath);
        }
        return;
    }

    // 3. Шаг 2: Установка зависимостей с помощью wpm
    std::cout << "\n--- Step 2: Installing dependencies with WPM ---" << std::endl;
    std::string wpm_command = "\"" + wpm_executable.string() + "\" install";
    // Запускаем wpm из директории свежесозданного проекта
    if (!executeCommand(wpm_command, projectPath)) {
        std::cerr << "❌ Dependency installation failed. Please check 'packages.json' and run 'wpm install' manually inside the project directory." << std::endl;
        // Проект создан, но зависимости не установлены. Не удаляем его.
        return;
    }

    // 4. Добавляем проект в центральный список отслеживания
    auto projects = findTrackedProjects();
    ProjectInfo newProj;
    newProj.name = projectName;
    newProj.projectPath = fs::absolute(projectPath);
    newProj.requiredEngineVersion = latestEditor.versionString;
    projects.push_back(newProj);
    saveTrackedProjects(projects);

    std::cout << "\n✅ Successfully created and initialized project '" << projectName << "'." << std::endl;
    std::cout << "=================================================" << std::endl;
}


// --- 4. MAIN APPLICATION LOGIC & DISPATCHER ---

void printUsage() {
    std::cout << "--- Wudgine Hub CLI ---\n";
    std::cout << "A tool for managing your Wudgine projects and editor installs.\n\n";
    std::cout << "Usage: whub <command> [arguments]\n\n";
    std::cout << "Available Commands:\n";
    std::cout << "  editors                 List all installed editor versions.\n";
    std::cout << "  projects                List all tracked projects.\n";
    std::cout << "  install <version>       Download and install an editor version (e.g., 2025.1.0).\n";
    std::cout << "  new <project_name>      Create a new project in the current directory.\n";
    std::cout << "  help                    Show this help message.\n";
}

int main(int argc, char* argv[]) {
    try {
        fs::create_directories(HUB_ROOT_DIR);
        fs::create_directories(EDITORS_DIR);
    } catch (const fs::filesystem_error& e) {
        std::cerr << "❌ FATAL: Could not create required directories in "
                  << HUB_ROOT_DIR << ": " << e.what() << std::endl;
        return 1;
    }

    if (argc < 2) {
        printUsage();
        return 0;
    }

    // 1. Преобразуем char* argv[] в удобный std::vector<std::string>
    const std::vector<std::string> args(argv, argv + argc);

    std::string command = toLower(argv[1]);

    if (command == "editors" || command == "list-editors") {
        runListEditorsCommand();
    } else if (command == "projects" || command == "list-projects") {
        runListProjectsCommand();
    } else if (command == "install") {
        if (argc < 3) {
            std::cerr << "❌ Error: The 'install' command requires a version string." << std::endl;
            return 1;
        }
        runInstallCommand(argv[2]);
    } else if (command == "new" || command == "create") {
        if (argc < 3) {
            std::cerr << "❌ Error: The 'new' command requires a project name." << std::endl;
            return 1;
        }
        auto projectFolderPath = fs::current_path();

        if (auto projectFolderPathArg = getCmdOption(args, "--path")) {
            projectFolderPath = projectFolderPathArg.value();
        }

        runNewProjectCommand(projectFolderPath, argv[2]);
    } else if (command == "help") {
        printUsage();
    } else {
        std::cerr << "❌ Error: Unknown command '" << argv[1] << "'.\n";
        printUsage();
        return 1;
    }

    return 0;
}