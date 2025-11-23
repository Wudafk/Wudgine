#include "include/HubManager.hpp"
#include "nlohmann/json.hpp"
#include <fstream>
#include <iostream>
#include <algorithm>
#include "Wudgine.Hub.CLI.API/API.hpp"

using json = nlohmann::json;

// const fs::path HubManager::HUB_ROOT_DIR = fs::path(getenv("HOME")) / ".wudgine/hub";
// const fs::path HubManager::EDITORS_DIR = HubManager::HUB_ROOT_DIR / "editors";
// const fs::path HubManager::PROJECTS_FILE = HubManager::HUB_ROOT_DIR / "projects.json";

// Scans the installation directory to find all installed editor versions.
std::vector<EditorVersion> HubManager::findInstalledEditors() {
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
std::vector<ProjectInfo> HubManager::findTrackedProjects() {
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

void HubManager::saveTrackedProjects(const std::vector<ProjectInfo>& projects) {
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