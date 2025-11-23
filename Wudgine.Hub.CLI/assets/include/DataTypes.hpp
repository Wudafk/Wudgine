// include/DataTypes.hpp
#pragma once // Стандартный способ защиты от двойного включения

#include <string>
#include <filesystem>

namespace fs = std::filesystem;

// Represents the release channel for an engine version.
enum class ReleaseChannel {
    STABLE,
    BETA,
    ALPHA,
    UNKNOWN
};

// Holds metadata about a single installed version of the Wudgine Engine.
struct EditorVersion {
    std::string versionString;
    fs::path installPath;
    ReleaseChannel channel = ReleaseChannel::UNKNOWN;
};

// Holds metadata about a user's Wudgine project.
struct ProjectInfo {
    std::string name;
    fs::path projectPath;
    std::string requiredEngineVersion;
};