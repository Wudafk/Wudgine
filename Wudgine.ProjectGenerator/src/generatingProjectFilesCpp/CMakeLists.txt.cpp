#include <map>
#include <string>

const std::map<std::string, std::string> MainCMakeLists_txt = {
    {
        "projectRelativeDirPath", "CMakeLists.txt"
    },
    {
        "content", R"raw(
# /корень_проекта/CMakeLists.txt
add_subdirectory("${CMAKE_SOURCE_DIR}/.library/.cmake")
cmake_minimum_required(VERSION 3.20 FATAL_ERROR)
project("${ProjectName}" VERSION 1.0)
)raw"
    }
};
