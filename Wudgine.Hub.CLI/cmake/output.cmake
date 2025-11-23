# --- Wudgine Hub Integration (Cross-Platform) ---
message(STATUS "Wudgine Hub: Поиск системного конфигурационного файла...")

set(WUDGINE_FOLDER_NAME ".wudgine")
set(WUDGINE_ROOT "")

# Проверяем, является ли система Windows
if(WIN32)
    # Для Windows используем %USERPROFILE%
    if(DEFINED ENV{USERPROFILE})
        set(WUDGINE_ROOT "$ENV{USERPROFILE}/${WUDGINE_FOLDER_NAME}")
    endif()
    # Проверяем, является ли система Unix-подобной (macOS, Linux)
elseif(UNIX)
    # Для Unix-подобных систем используем $HOME
    if(DEFINED ENV{HOME})
        set(WUDGINE_ROOT "$ENV{HOME}/${WUDGINE_FOLDER_NAME}")
    endif()
endif()

set(WUDGINE_HUB_DEV_CONFIG_PATH "${WUDGINE_ROOT}/hub/wudgine.hub.dev.config.cmake")

# Теперь, когда путь определён, проверяем наличие файла и подключаем его
if(WUDGINE_HUB_DEV_CONFIG_PATH AND EXISTS "${WUDGINE_HUB_DEV_CONFIG_PATH}")
    include("${WUDGINE_HUB_DEV_CONFIG_PATH}")
endif()
# --- End Wudgine Hub Integration ---

set(TARGET_DIR "${WUDGINE_ROOT}/hub/editors/${WUDGINE_HUB_DEV_SELECTED_EDITOR_VERSION}/sdk")
message(STATUS "CHECK TARGET_DIR = ${TARGET_DIR}")
set(BIN_OUTPUT_DIR "${TARGET_DIR}/bin")
set(LIB_OUTPUT_DIR "${TARGET_DIR}/lib")