#include <map>
#include <string>

const std::map<std::string, std::string> settings_cmake = {
    {
        "projectRelativeDirPath", ".library/.cmake/settings.cmake"
    },
    {
        "content", R"raw(
set(ProjectName "ProjectName")
set(ProjectTarget "ProjectName")
)raw"
    }
};
