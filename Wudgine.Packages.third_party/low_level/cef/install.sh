#!/bin/bash
set -euo pipefail

#WUDGINE_ROOT="/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/.wudgine"

if [[ -n WUDGINE_ROOT ]]; then
  SCRIPT_DIR="$(cd "$(dirname "$(realpath "${BASH_SOURCE[0]}")")" && pwd)"
  WUDGINE_ROOT=$(realpath ${SCRIPT_DIR}/../../.wudgine)
fi

THIRD_PARTY_DIR="${WUDGINE_ROOT}/.third_party"
echo "qweqwe THIRD_PARTY_DIR = ${THIRD_PARTY_DIR}"
mkdir -p "${THIRD_PARTY_DIR}"  # убедимся, что папка существует

# Найдите последнюю версию на https://cef-builds.spotifycdn.com/index.html#macos64 и обновите эту строку
CEF_VERSION="139.0.30+gd4551db+chromium-139.0.7258.139"
BASE_URL="https://cef-builds.spotifycdn.com"
ARCHIVE_FILE_NAME="cef_binary_${CEF_VERSION}_macosarm64.tar.bz2"
ARCHIVE_FILE_PATH="${THIRD_PARTY_DIR}/${ARCHIVE_FILE_NAME}"
LOG_PREFIX="[cef-installer]"

echo "$LOG_PREFIX Загрузка CEF SDK ${CEF_VERSION}..."
curl -L -o "${ARCHIVE_FILE_PATH}" "${BASE_URL}/${ARCHIVE_FILE_NAME}"

# 🔍 Проверка MIME - Обратите внимание: CEF использует .tar.bz2
MIME_TYPE=$(file --mime-type -b "${ARCHIVE_FILE_PATH}")
if [[ "$MIME_TYPE" != "application/x-bzip2" ]]; then
    echo "$LOG_PREFIX ❌ Неожиданный MIME-тип: $MIME_TYPE"
    exit 1
fi

# 📂 Распаковка
echo "$LOG_PREFIX Распаковка SDK..."
mkdir -p "${THIRD_PARTY_DIR}"

TEMP_DIR="${THIRD_PARTY_DIR}/cef_binary_${CEF_VERSION}"
FINAL_DIR="${THIRD_PARTY_DIR}/cef"
mkdir -p "$TEMP_DIR"
tar -xf "${ARCHIVE_FILE_PATH}" -C "$TEMP_DIR" --strip-components=1

# ✏️ Переименование папки
echo "$LOG_PREFIX Переименование папки в '$FINAL_DIR'..."
if [ -d "${FINAL_DIR}" ]; then
  rm -rf "${FINAL_DIR}"
else
  echo "Папка не найдена"
fi

mv "$TEMP_DIR" "$FINAL_DIR"

# 🧹 Очистка загруженного файла
rm "${ARCHIVE_FILE_PATH}"

# 🌱 Настройка окружения
echo "$LOG_PREFIX Настройка переменных окружения..."
# Основная папка CEF содержит фреймворки и другие необходимые файлы
echo "export CEF_PATH=$(pwd)/$FINAL_DIR" >> ~/.bash_profile
echo 'export PATH=$CEF_PATH/bin:$PATH' >> ~/.bash_profile
echo 'export DYLD_FRAMEWORK_PATH=$CEF_PATH/Frameworks:$DYLD_FRAMEWORK_PATH' >> ~/.bash_profile

echo "$LOG_PREFIX ✅ CEF SDK ${CEF_VERSION} установлен. Перезапустите оболочку или выполните 'source ~/.bash_profile', чтобы применить изменения."


# === Replace CMakeLists.txt code ===

#sed -i.bak '/if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}\/tests")/ {
#    :a
#    N
#    /endif()/!ba
#    s/.*\nif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}\/tests\/cefclient")\n.*endif()$/add_subdirectory("${CMAKE_SOURCE_DIR}/WudgineHull" "${CMAKE_SOURCE_DIR}/.wudgine")/
#}' "${FINAL_DIR}/CMakeLists.txt"
#sed -i.bak '
#/if(EXISTS "\${CMAKE_CURRENT_SOURCE_DIR}\/tests")/,/endif()/ {
#  d
#  a\
#add_subdirectory("${CMAKE_SOURCE_DIR}/WudgineHull" "${CMAKE_SOURCE_DIR}/.wudgine")
#}
#/if(EXISTS "\${CMAKE_CURRENT_SOURCE_DIR}\/tests\/cefclient")/,/endif()/d
#' "${FINAL_DIR}/CMakeLists.txt"
#sed -i.bak '
#/if(EXISTS "\${CMAKE_CURRENT_SOURCE_DIR}\/tests")/,/endif()/d
#/if(EXISTS "\${CMAKE_CURRENT_SOURCE_DIR}\/tests\/cefclient")/,/endif()/ {
#  /endif()/a\
#set(PROJECT_ROOT "${CMAKE_SOURCE_DIR}/../../..")\
#add_subdirectory("${PROJECT_ROOT}/src/Hull.cef" "${PROJECT_ROOT}/.wudgine/src/Hull.cef")
#  d
#}
#' "${FINAL_DIR}/CMakeLists.txt"
#rm -rf "${THIRD_PARTY_DIR}/cef/tests"
#ln -s ${WUDGINE_ROOT}../src/Hull.cef ${WUDGINE_ROOT}/.third_party/cef/src/Hull.cef