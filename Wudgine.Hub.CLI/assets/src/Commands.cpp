#include "include/Commands.hpp"
#include "../../packages/Wudgine.Hub.CLI.API/include/Wudgine.Hub.CLI.API/Pathes.hpp"
#include "include/HubManager.hpp"
#include "include/CreationPipeline/PipelineContext.hpp"
#include "include/Pipelines/NativeProjectCreationPipeline.hpp"
#include "include/Pipelines/FrontendProjectCreationPipeline.hpp"

#include <iostream>
#include <memory>

// Вспомогательные функции, используемые только командами
// namespace {
    // A simple, robust command executor.
    bool Commands::executeCommand(const std::string& command, const fs::path& working_dir) {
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

// }


void Commands::runListEditorsCommand() {
    std::cout << "=== Installed Wudgine Editor Versions ===" << std::endl;
    std::cout << "=== Installed Wudgine Editor Versions ===" << std::endl;
    auto editors = HubManager::findInstalledEditors();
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



void Commands::runListProjectsCommand() {
    std::cout << "=== Tracked Wudgine Projects ===" << std::endl;
    auto projects = HubManager::findTrackedProjects();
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

void Commands::runInstallCommand(const std::string& version) {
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


void Commands::runNewProjectCommand(const fs::path& projectFolderPath, const std::string& projectName) {
    std::cout << "=== Create New Wudgine Project: " << projectName << " ===" << std::endl;

    // --- Шаг 1: Предварительные проверки ---
    auto editors = HubManager::findInstalledEditors();
    if (editors.empty()) {
        std::cerr << "❌ Cannot create a project. No editor versions are installed." << std::endl;
        return;
    }

    fs::path projectRootPath = projectFolderPath / projectName;
    if (fs::exists(projectRootPath)) {
        std::cerr << "❌ A directory named '" << projectName << "' already exists at this location." << std::endl;
        return;
    }

    // --- Шаг 2: Выбор версии редактора (логика остается прежней) ---
    // (В будущем эту логику тоже можно вынести в отдельный класс/функцию)
    EditorVersion editorToUse = editors.front(); // По умолчанию последняя
    std::cout << "Using latest installed editor: " << editorToUse.versionString << std::endl;

    // --- Шаг 3: Создание корневой папки проекта ---
    try {
        fs::create_directory(projectRootPath);
    } catch (const fs::filesystem_error& e) {
        std::cerr << "❌ Failed to create root project directory: " << e.what() << std::endl;
        return;
    }

    // --- Шаг 4: Определение и запуск пайплайнов ---
    PipelineContext context = {projectRootPath, projectName, editorToUse};

    // Собираем все шаги, которые нужно выполнить
    std::vector<std::unique_ptr<ProjectCreationPipeline>> pipelines;
    pipelines.push_back(std::make_unique<NativeProjectCreationPipeline>());
    pipelines.push_back(std::make_unique<FrontendProjectCreationPipeline>());
    // В будущем сюда можно добавлять другие пайплайны по условию

    bool all_ok = true;
    for (const auto& pipeline : pipelines) {
        if (!pipeline->execute(context)) {
            all_ok = false;
            std::cerr << "❌ Pipeline '" << pipeline->getName() << "' failed. Aborting." << std::endl;
            break;
        }
    }

    // --- Шаг 5: Финализация или очистка ---
    if (all_ok) {
        // Добавляем проект в центральный список отслеживания
        auto projects = HubManager::findTrackedProjects();
        ProjectInfo newProj;
        newProj.name = projectName;
        newProj.projectPath = fs::absolute(projectRootPath);
        newProj.requiredEngineVersion = editorToUse.versionString;
        projects.push_back(newProj);
        HubManager::saveTrackedProjects(projects);

        std::cout << "\n✅ Successfully created and initialized project '" << projectName << "'." << std::endl;
        std::cout << "=================================================" << std::endl;
    } else {
        // Если какой-то шаг провалился, удаляем всё, что успели создать
        std::cout << "\n-> Cleaning up failed project creation..." << std::endl;
        fs::remove_all(projectRootPath);
    }
}
