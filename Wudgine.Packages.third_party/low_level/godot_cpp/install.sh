#!/bin/bash

# Exit immediately if a command exits with a non-zero status.
set -e

echo "--- Processing godot-cpp ---"
GODOT_CPP_NAME="godot-cpp"
GODOT_CPP_URL="https://github.com/godotengine/godot-cpp"
#GODOT_CPP_VERSION="4.4" # Or your specific tag like "4.2.2-stable" - adjust as needed
GODOT_CPP_VERSION="godot-4.4.1-stable" # Or your specific tag like "4.2.2-stable" - adjust as needed

if [[ ! "$1" == "Build" ]]; then
#  Build "${GODOT_CPP_NAME}" "${JOLT_BUILD_DIR}"
#else
  DownloadDependency "${GODOT_CPP_NAME}" "${GODOT_CPP_VERSION}" "${GODOT_CPP_URL}"
fi

#https://github.com/godotengine/godot-cpp/tree/godot-4.4.1-stable
#https://github.com/godotengine/godot-cpp/archive/refs/tags/godot-4.4.1-stable.zip
#https://github.com/godotengine/godot-cpp/tree/godot-4.4.1-stable.zip