#pragma once

#include <fstream>
#include <iostream>

const std::string SDK_BIN_DIR_NAME = "sdk/bin";
namespace fs = std::filesystem;

const fs::path HUB_ROOT_DIR = fs::path(getenv("HOME")) / ".wudgine/hub";
const fs::path EDITORS_DIR = HUB_ROOT_DIR / "editors";
const fs::path PROJECTS_FILE = HUB_ROOT_DIR / "projects.json";

// The base URL for downloading new engine versions.
const std::string BASE_DOWNLOAD_URL = "https://wudgine.s3.amazonaws.com/releases/";