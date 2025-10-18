set(DEPENDENCY_INSTALL_FOLDER_NAME "install")
set(STB_SUBMODULE_PATH "${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.stb.${DEPENDENCY_INSTALL_FOLDER_NAME}@master")

# Проверяем, существует ли папка
if(NOT EXISTS "${STB_SUBMODULE_PATH}/stb_image.h")
    message(FATAL_ERROR "stb submodule not found at ${STB_SUBMODULE_PATH}. Please run the install script.")
endif()

# Создаём интерфейсную библиотеку.
# INTERFACE означает, что нет исходных файлов для компиляции,
# только заголовочные файлы для включения.
add_library(stb_imageInterface INTERFACE)

# Указываем путь к заголовочным файлам для этой библиотеки.
target_include_directories(stb_imageInterface INTERFACE "${STB_SUBMODULE_PATH}")

add_library(tp::stb_image ALIAS stb_imageInterface)
