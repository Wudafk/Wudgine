#include <map>
#include <string>

const std::map<std::string, std::string> project_cmake = {
    {
        "projectRelativeDirPath", ".library/.cmake/project.cmake"
    },
    {
        "content", R"raw(
set(ProjectName "Example Project Name")
)raw"
    }
};
