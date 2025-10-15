#!/bin/bash
set -euo pipefail

WEBGPU_ROOT="${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.webgpu.source"

WEBGPU_NATIVE_SRC="${WEBGPU_ROOT}/wgpu-native"
BUILD_DIR="${WEBGPU_NATIVE_SRC}/build"
INSTALL_DIR="${WEBGPU_ROOT}/install"
LOG_PREFIX="[webgpu-builder]"

echo "$LOG_PREFIX Начинаем сборку wgpu-native..."

# 1. Создание каталога сборки
mkdir -p "${BUILD_DIR}"
cd "${BUILD_DIR}"

# 2. Настройка CMake
echo "$LOG_PREFIX Настройка CMake..."
# Мы используем WGPU_BUILD_WGPU_NATIVE_STATIC, чтобы получить статическую либу,
# что упрощает распространение, и WGPU_NATIVE_INSTALL для установки в нашу папку.
cmake .. \
    -DCMAKE_BUILD_TYPE=Release \
    -DWGPU_NATIVE_INSTALL=ON \
    -DCMAKE_INSTALL_PREFIX="${INSTALL_DIR}" \
    -DWGPU_BUILD_WGPU_NATIVE_STATIC=ON \
    -DCMAKE_C_COMPILER=$(which clang) \
    -DCMAKE_CXX_COMPILER=$(which clang++)

# 3. Запуск сборки
echo "$LOG_PREFIX Запуск сборки..."
cmake --build . --target install -j $(sysctl -n hw.ncpu)

echo "$LOG_PREFIX Сборка и установка WebGPU завершена. 🎉"
echo "$LOG_PREFIX Библиотека находится в ${INSTALL_DIR}/lib"