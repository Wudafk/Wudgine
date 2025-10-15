#!/bin/bash
set -euo pipefail

SDK_VERSION="1.4.328.1"

# Укажите целевую папку
VULKAN_INSTALL_DIR="$THIRD_PARTY_DEPS_SOURCES_DIR/com.third_party.vulkan.source"
#mkdir -p "$VULKAN_INSTALL_DIR"

# Предполагаем, что .dmg файл уже скачан и смонтирован
# Путь к приложению установщика:
INSTALLER_APP_PATH="${THIRD_PARTY_DEPS_SOURCES_DIR}/vulkansdk-macOS-${SDK_VERSION}.app"
INSTALLER_PATH="${INSTALLER_APP_PATH}/Contents/MacOS/vulkansdk-macOS-${SDK_VERSION}"

echo "Попытка тихой установки Vulkan SDK..."

# Используйте следующие флаги для автоматизации:
sudo "$INSTALLER_PATH" \
  --root "$VULKAN_INSTALL_DIR" \
  --accept-licenses \
  --default-answer \
  --confirm-command install

sudo rm -rf $INSTALLER_APP_PATH
echo "Проверьте папку $VULKAN_INSTALL_DIR на наличие файлов."