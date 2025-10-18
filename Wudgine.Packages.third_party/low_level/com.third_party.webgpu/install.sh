#!/bin/bash
set -euo pipefail

WEBGPU_DIR="${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.webgpu.${DEPENDENCY_INSTALL_FOLDER_NAME}"
LOG_PREFIX="[webgpu-installer]"

echo "$LOG_PREFIX Настройка каталога ${WEBGPU_DIR}..."
mkdir -p "${WEBGPU_DIR}"

# 1. Добавление wgpu-native как git submodule
# Мы будем использовать wgpu-native, который содержит C-API и заголовки.
REPO_URL="https://github.com/gfx-rs/wgpu-native.git"

if [[ ! -d "${WEBGPU_DIR}/wgpu-native" ]]; then
    echo "$LOG_PREFIX Клонирование wgpu-native как submodule..."
    # Для корректной работы submodule нужно вызвать из корня проекта.
    # В рамках данного скрипта мы клонируем вручную.
    git clone "${REPO_URL}" "${WEBGPU_DIR}/wgpu-native"

    # Рекурсивно обновляем submodule внутри wgpu-native (для webgpu.h)
    (cd "${WEBGPU_DIR}/wgpu-native" && git submodule update --init --recursive)
else
    echo "$LOG_PREFIX wgpu-native уже существует. Обновление..."
    (cd "${WEBGPU_DIR}/wgpu-native" && git pull && git submodule update --init --recursive)
fi

# 2. Скачивание C++ обертки webgpu.hpp
# Это официальная обертка, которая делает C-API более удобным (WGPUTexture -> wgpu::Texture)
CPP_WRAPPER_URL="https://raw.githubusercontent.com/webgpu-native/webgpu-headers/main/webgpu.hpp"
CPP_WRAPPER_PATH="${WEBGPU_DIR}/include"

echo "$LOG_PREFIX Скачивание webgpu.hpp..."
mkdir -p "${CPP_WRAPPER_PATH}"
curl -L -o "${CPP_WRAPPER_PATH}/webgpu.hpp" "${CPP_WRAPPER_URL}"

# 3. Установка бинарных файлов (требуется отдельная сборка или скачивание)
# В отличие от Vulkan SDK, wgpu-native чаще всего требует отдельной сборки,
# но мы предположим, что бинарный файл (например, libwgpu_native.dylib)
# будет создан или предоставлен в папку "${WEBGPU_DIR}/lib"

echo "$LOG_PREFIX ✅ Установка WebGPU завершена. Требуется сборка wgpu-native с помощью CMake."