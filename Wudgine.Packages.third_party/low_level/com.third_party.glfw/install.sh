#!/bin/bash
set -euo pipefail

#exit 1

# Используем конкретную стабильную версию GLFW
GLFW_VERSION="${PKG_VERSION}"
BASE_URL="https://github.com/glfw/glfw/releases/download/${GLFW_VERSION}"
ARCHIVE_FILE_NAME="glfw-${GLFW_VERSION}.zip"
ARCHIVE_FILE_PATH="${THIRD_PARTY_DEPS_SOURCES_DIR}/${ARCHIVE_FILE_NAME}"
GLFW_DIR_NAME="glfw-${GLFW_VERSION}"
FINAL_DIR="${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.glfw.${DEPENDENCY_INSTALL_FOLDER_NAME}@${PKG_VERSION}"
LOG_PREFIX="[glfw-installer]"

echo "$LOG_PREFIX Загрузка GLFW ${GLFW_VERSION}..."
LOAD_URL="${BASE_URL}/${ARCHIVE_FILE_NAME}"
echo "$LOG_PREFIX Загрузка GLFW ${GLFW_VERSION}... LOAD_URL = ${LOAD_URL}"

curl -L -o "${ARCHIVE_FILE_PATH}" "${LOAD_URL}"

if [ ! -s "${ARCHIVE_FILE_PATH}" ]; then
    echo "$LOG_PREFIX ❌ Ошибка загрузки. Файл пуст или не существует."
    rm -f "${ARCHIVE_FILE_PATH}"
    exit 1
fi

echo "$LOG_PREFIX Распаковка..."
if [ -d "${FINAL_DIR}" ]; then
    echo "$LOG_PREFIX Папка назначения уже существует, удаляем её."
    rm -rf "${FINAL_DIR}"
fi

unzip -q "${ARCHIVE_FILE_PATH}" -d "${THIRD_PARTY_DEPS_SOURCES_DIR}"
mv "${THIRD_PARTY_DEPS_SOURCES_DIR}/${GLFW_DIR_NAME}" "${FINAL_DIR}"

rm "${ARCHIVE_FILE_PATH}"

if [ -d "${FINAL_DIR}" ]; then
    echo "$LOG_PREFIX 🎉 GLFW успешно установлен в ${FINAL_DIR}"
else
    echo "$LOG_PREFIX ❌ Ошибка установки."
    exit 1
fi

echo "$LOG_PREFIX Чтобы CMake нашел GLFW, вы должны собрать и установить его в системную директорию (или указать CMAKE_PREFIX_PATH)."