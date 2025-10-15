#include <map>
#include <string>

const std::map<std::string, std::string> ProjectCMakeLists_txt = {
    {
        "projectRelativeDirPath", "assets/CMakeLists.txt"
    },
    {
        "content", R"raw(
message(STATUS "ProjectName = ${ProjectName}")

target_link_libraries(WudgineProject PUBLIC w:Debug)
)raw"
    }
};
