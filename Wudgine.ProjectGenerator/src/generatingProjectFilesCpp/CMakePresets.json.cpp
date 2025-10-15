#include <map>
#include <string>

const std::map<std::string, std::string> CMakePresets_json = {
    {
        "projectRelativeDirPath", "CMakePresets.json"
    },
    {
        "content", R"raw(
{
  "version": 3,
  "cmakeMinimumRequired": {
    "major": 3,
    "minor": 15,
    "patch": 0
  },
  "configurePresets": [
    {
      "name": "WudgineRelease",
      "displayName": "Wudgine Release",
      "description": "Release build configuration",
      "binaryDir": "${sourceDir}/.library/.build/.build_cmake/Release",
      "generator": "Ninja Multi-Config",
      "cacheVariables": {
        "CMAKE_INSTALL_PREFIX": "${sourceDir}/build/out",
        "CMAKE_BUILD_TYPE": "Release"
      }
    },
    {
      "name": "WudgineDebug",
      "displayName": "Wudgine Debug",
      "description": "Debug build configuration",
      "binaryDir": "${sourceDir}/.library/.build/.build_cmake/Debug",
      "generator": "Ninja Multi-Config",
      "cacheVariables": {
        "CMAKE_INSTALL_PREFIX": "${sourceDir}/build/out",
        "CMAKE_BUILD_TYPE": "Debug"
      }
    }
  ],
  "buildPresets": [
    {
      "name": "WudgineRelease",
      "configurePreset": "WudgineRelease",
      "targets": ["install"]
    },
    {
      "name": "WudgineDebug",
      "configurePreset": "WudgineDebug",
      "targets": ["install"]
    }
  ]
}
)raw"
    }
};
