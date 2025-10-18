#include <map>
#include <string>

const std::map<std::string, std::string> output_cmake = {
    {
        "projectRelativeDirPath", ".library/.cmake/output.cmake"
    },
    {
        "content", R"raw(
set(TARGET_DIR "${CMAKE_INSTALL_PREFIX}")
set(BIN_OUTPUT_DIR "${TARGET_DIR}/bin")
set(LIB_OUTPUT_DIR "${TARGET_DIR}/lib")
)raw"
    }
};
