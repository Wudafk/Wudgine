#!/bin/bash

# Exit immediately if a command exits with a non-zero status.
set -e

echo "--- Processing enet ---"

# --- Configuration for enet ---
# Using the user's naming convention for the destination folder.
ENET_NAME="com.third_party.enet.source"
# Official ENet repository URL.
ENET_URL="https://github.com/lsalzman/enet"
# A recent stable tag for ENet.
ENET_TAG="v1.3.18"

# This function downloads a dependency from a Git repository for a specific tag.
DownloadDependency() {
  DEP_NAME=$1
  DEP_GIT_TAG=$2
  DEP_GIT_URL=$3

  echo "Install ${DEP_NAME}..."

  # Check if the directory already exists to avoid re-downloading.
  if [ -d "${THIRD_PARTY_DEPS_SOURCES_DIR}/${DEP_NAME}" ]; then
    echo "Dependency ${DEP_NAME} already exists."
    return;
  fi

  # Ensure the target directory for sources exists.
  mkdir -p "${THIRD_PARTY_DEPS_SOURCES_DIR}"

  echo "Cloning from ${DEP_GIT_URL} (tag: ${DEP_GIT_TAG})..."

  # Clone the specific version (tag) of the repository.
  # --depth 1 is used for a shallow clone to save space and time.
  git clone --branch "${DEP_GIT_TAG}" --depth 1 "${DEP_GIT_URL}" "${THIRD_PARTY_DEPS_SOURCES_DIR}/${DEP_NAME}" || {
      echo "Error: Failed to clone ${DEP_NAME}."
      exit 1
  }

  echo "Dependency ${DEP_NAME} installed successfully in ${THIRD_PARTY_DEPS_SOURCES_DIR}/${DEP_NAME}"
}

# --- Main execution logic ---
# You can extend this script by adding more dependencies and calling DownloadDependency for each.
# The script checks the first argument. If it is "Build", it will skip the download.
# This logic can be used to separate download and build steps.
if [[ "$1" != "Build" ]]; then
  DownloadDependency "${ENET_NAME}" "${ENET_TAG}" "${ENET_URL}"
fi
