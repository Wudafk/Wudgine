// include/Commands.hpp
#pragma once

#include <string>
#include <filesystem>

namespace fs = std::filesystem;

namespace Commands {
    bool executeCommand(const std::string& command, const fs::path& working_dir = "");
    void runListEditorsCommand();
    void runListProjectsCommand();
    void runInstallCommand(const std::string& version);
    void runNewProjectCommand(const fs::path& projectFolderPath, const std::string& projectName);
}