#!/bin/bash
set -euo pipefail

#mkdir -p "${THIRD_PARTY_DEPS_SOURCES_DIR}/vulkan/install"  # убедимся, что папка существует

SDK_VERSION="1.4.328.1"
BASE_URL="https://sdk.lunarg.com/sdk/download/${SDK_VERSION}/mac"
ZIP_FILE_NAME="vulkan-sdk-${SDK_VERSION}-mac.zip"
ZIP_FILE_PATH="${THIRD_PARTY_DEPS_SOURCES_DIR}/${ZIP_FILE_NAME}"
LOG_PREFIX="[vulkan-installer]"

echo "$LOG_PREFIX Downloading Vulkan SDK ${SDK_VERSION}..."
curl -L -o "${ZIP_FILE_PATH}" "${BASE_URL}/${ZIP_FILE_NAME}"

# 🔍 MIME check
MIME_TYPE=$(file --mime-type -b "${ZIP_FILE_PATH}")
if [[ "$MIME_TYPE" != "application/zip" ]]; then
    echo "$LOG_PREFIX ❌ Unexpected MIME type: $MIME_TYPE"
    exit 1
fi


TEMP_DIR="${THIRD_PARTY_DEPS_SOURCES_DIR}"
FINAL_DIR="${THIRD_PARTY_DEPS_SOURCES_DIR}"
# 📂 Extract
echo "$LOG_PREFIX Extracting SDK..."
unzip -q "${ZIP_FILE_PATH}" -d "$TEMP_DIR"
SDK_DIR="$(basename "$ZIP_FILE_NAME" .zip)"

if [ $TEMP_DIR != $FINAL_DIR ]; then
  # ✏️ Переименование папки
  echo "$LOG_PREFIX Переименование папки в '$FINAL_DIR'..."
  if [ -d "${FINAL_DIR}" ]; then
    rm -rf "${FINAL_DIR}"
  else
    echo "Папка не найдена"
  fi

  mv "$TEMP_DIR" "$FINAL_DIR"
fi

# 🧹 Очистка загруженного файла
rm "${ZIP_FILE_PATH}"

# 🌱 Export environment
echo "$LOG_PREFIX Configuring environment..."
echo "export VULKAN_SDK=$(pwd)/${SDK_DIR}/macOS" >> ~/.bashrc
echo 'export PATH=$VULKAN_SDK/bin:$PATH' >> ~/.bashrc
echo 'export DYLD_LIBRARY_PATH=$VULKAN_SDK/lib:$DYLD_LIBRARY_PATH' >> ~/.bashrc
echo 'export VK_LAYER_PATH=$VULKAN_SDK/etc/vulkan/explicit_layer.d' >> ~/.bashrc
echo 'export VK_ICD_FILENAMES=$VULKAN_SDK/etc/vulkan/icd.d/MoltenVK_icd.json' >> ~/.bashrc

echo "$LOG_PREFIX ✅ Vulkan SDK ${SDK_VERSION} installed. Restart your shell to apply changes."
