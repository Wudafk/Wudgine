#!/bin/bash
set -euo pipefail

# Используем конкретную стабильную версию, например, 1.0.1
# Это надёжнее, чем "unstable".
GLM_VERSION="${PKG_VERSION}"
BASE_URL="https://github.com/g-truc/glm/archive/refs/tags"
ARCHIVE_FILE_NAME="${GLM_VERSION}.zip"
ARCHIVE_FILE_PATH="${THIRD_PARTY_DEPS_SOURCES_DIR}/${ARCHIVE_FILE_NAME}"
GLM_DIR_NAME="glm-${GLM_VERSION}"
FINAL_DIR="${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.glm.${DEPENDENCY_INSTALL_FOLDER_NAME}@${PKG_VERSION}"
LOG_PREFIX="[glm-installer]"

echo "$LOG_PREFIX Загрузка GLM ${GLM_VERSION}..."
curl -L -o "${ARCHIVE_FILE_PATH}" "${BASE_URL}/${ARCHIVE_FILE_NAME}"

# 🔍 Проверка на успешную загрузку
if [ ! -s "${ARCHIVE_FILE_PATH}" ]; then
    echo "$LOG_PREFIX ❌ Ошибка загрузки. Файл пуст или не существует."
    rm -f "${ARCHIVE_FILE_PATH}"
    exit 1
fi

# 📂 Распаковка
echo "$LOG_PREFIX Распаковка..."
if [ -d "${FINAL_DIR}" ]; then
    echo "$LOG_PREFIX Папка назначения уже существует, удаляем её."
    rm -rf "${FINAL_DIR}"
fi

unzip -q "${ARCHIVE_FILE_PATH}" -d "$THIRD_PARTY_DEPS_SOURCES_DIR"
mv "${THIRD_PARTY_DEPS_SOURCES_DIR}/${GLM_DIR_NAME}" "$FINAL_DIR"

# 🧹 Очистка загруженного файла
rm "${ARCHIVE_FILE_PATH}"

# 🔍 Проверка, что GLM установлен
if [ -d "${FINAL_DIR}" ]; then
    echo "$LOG_PREFIX ✅ GLM установлен в '$FINAL_DIR'."
else
    echo "$LOG_PREFIX ❌ Ошибка установки GLM. Папка не найдена."
    exit 1
fi

echo "$LOG_PREFIX Готово. Чтобы использовать GLM, добавьте следующие строки в ваш CMakeLists.txt:"
echo ""
echo "    # Добавляем путь к GLM в ваш проект"
echo "    target_include_directories(\${PROJECT_NAME} PUBLIC \"\${CMAKE_SOURCE_DIR}/.third_party/glm\")"
echo ""