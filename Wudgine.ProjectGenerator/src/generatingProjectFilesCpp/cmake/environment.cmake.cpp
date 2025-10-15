#include <map>
#include <string>

const std::map<std::string, std::string> environment_cmake = {
    {
        "projectRelativeDirPath", ".library/.cmake/environment.cmake"
    },
    {
        "content", R"raw(
#set(WUDGINE_PACKAGES_INCLUDE_PATHS "")
#set(WUDGINE_PACKAGES_LINK_LIBS "")

set(THIRD_PARTY_DEPS_SOURCES_DIR "/Users/novaeiz/Wudafk/GameDev/Wudgine/system_shared/ThirdPartyDependencySources")

)raw"
    }
};
