#!/bin/bash
set -euo pipefail

SDL_SRC_DIR="${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.sdl.source/SDL"
BUILD_DIR="${SDL_SRC_DIR}/build"
INSTALL_DIR="${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.sdl.source/install"
LOG_PREFIX="[sdl3-builder]"

echo "$LOG_PREFIX Начинаем сборку SDL3..."

# 1. Создание каталога сборки
mkdir -p "${BUILD_DIR}"
cd "${BUILD_DIR}"

# 2. Настройка CMake
echo "$LOG_PREFIX Настройка CMake..."
# BUILD_SHARED_LIBS=OFF и SDL_STATIC=ON обеспечивают статическую линковку
cmake .. \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INSTALL_PREFIX="${INSTALL_DIR}" \
    -DBUILD_SHARED_LIBS=OFF \
    -DSDL_STATIC=ON \
    -DSDL_TESTS=OFF \
    -DCMAKE_C_COMPILER=$(which clang) \
    -DCMAKE_CXX_COMPILER=$(which clang++)

# 3. Запуск сборки
echo "$LOG_PREFIX Запуск сборки..."
cmake --build . --target install -j $(sysctl -n hw.ncpu)

echo "$LOG_PREFIX Сборка и установка SDL3 завершена. 🎉"
echo "$LOG_PREFIX Библиотека находится в ${INSTALL_DIR}/lib/libSDL3.a"
