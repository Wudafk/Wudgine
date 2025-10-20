#include <map>
#include <string>

const std::map<std::string, std::string> environment_cmake = {
    {
        "projectRelativeDirPath", ".library/.cmake/environment.cmake"
    },
    {
        "content", R"raw(
set(DEPENDENCY_INSTALL_FOLDER_NAME "install")

set(WUDGINE_FOLDER_NAME ".wudgine")

# Проверяем, является ли система Windows
if(WIN32)
    # Для Windows используем %USERPROFILE%
    if(DEFINED ENV{USERPROFILE})
        set(WUDGINE_ROOT "$ENV{USERPROFILE}/${WUDGINE_FOLDER_NAME}")
    endif()
    # Проверяем, является ли система Unix-подобной (macOS, Linux)
elseif(UNIX)
    # Для Unix-подобных систем используем $HOME
    if(DEFINED ENV{HOME})
        set(WUDGINE_ROOT "$ENV{HOME}/${WUDGINE_FOLDER_NAME}")
    endif()
endif()

set(THIRD_PARTY_DEPS_SOURCES_DIR "${WUDGINE_ROOT}/shared_data/packages_install")

)raw"
    }
};
