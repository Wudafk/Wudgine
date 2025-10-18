#!/bin/bash
set -euo pipefail

SDL_DIR="${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.sdl.${DEPENDENCY_INSTALL_FOLDER_NAME}"
LOG_PREFIX="[sdl3-installer]"

echo "$LOG_PREFIX Настройка каталога ${SDL_DIR}..."
mkdir -p "${SDL_DIR}"

# 1. Клонирование SDL3
REPO_URL="https://github.com/libsdl-org/SDL.git"
SDL_SRC_DIR="${SDL_DIR}/SDL"

if [[ ! -d "${SDL_SRC_DIR}" ]]; then
    echo "$LOG_PREFIX Клонирование SDL3..."
    # Клонируем ветку main (которая является SDL3)
    git clone --branch main "${REPO_URL}" "${SDL_SRC_DIR}"
else
    echo "$LOG_PREFIX SDL3 уже существует. Обновление..."
    (cd "${SDL_SRC_DIR}" && git pull)
fi

echo "$LOG_PREFIX ✅ Установка исходников SDL3 завершена. Требуется сборка с помощью CMake."
