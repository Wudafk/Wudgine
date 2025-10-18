#include <map>
#include <string>

const std::map<std::string, std::string> processSettings_cmake = {
    {
        "projectRelativeDirPath", ".library/.cmake/processSettings.cmake"
    },
    {
        "content", R"raw(
string(REPLACE " " "_" Project_Name_Value "${ProjectName}")
set(Project_Name "${Project_Name_Value}")
message(STATUS "1 Install ProjectName: ${ProjectName}")
)raw"
    }
};
