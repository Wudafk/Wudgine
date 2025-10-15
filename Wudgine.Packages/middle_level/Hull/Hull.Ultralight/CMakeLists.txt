#include(${CMAKE_SOURCE_DIR}/deps/Vulkan/Vulkan.cmake)
include(${CMAKE_SOURCE_DIR}/deps/Ultralight/Ultralight.cmake)

# Минимально необходимая версия CMake
cmake_minimum_required(VERSION 3.10)

# Определяем имя проекта
project(Wudgine.Hull VERSION 1.0.0 LANGUAGES CXX)

# Создаём список исходных файлов
set(APP_LINK_DIRS
        tp::Ultralight
        w:Window
        w:Window.PC.Ultralight
        w:Shell
        w:JSBridge.Ultralight
        tp::glfw
)
set(APP_SOURCES
)

# Используем GLOB_RECURSE для поиска файлов

file(GLOB_RECURSE COMMON_SOURCES
        src/**/*.cpp
)
list(APPEND APP_SOURCES ${COMMON_SOURCES})

# Условное добавление исходных файлов для каждой платформы.
if(APPLE)
    file(GLOB_RECURSE MACOS_SOURCES
            src/**/.mm
            # Добавьте другие файлы, специфичные для Mac
    )
    list(APPEND APP_SOURCES ${MACOS_SOURCES})
elseif(UNIX)
    file(GLOB_RECURSE LINUX_SOURCES
            src/**/.cpp
            # Добавьте другие файлы, специфичные для Linux
    )
    list(APPEND APP_SOURCES ${LINUX_SOURCES})
elseif(WIN32)
    file(GLOB_RECURSE WINDOWS_SOURCES
            src/**/.cpp
            # Добавьте другие файлы, специфичные для Windows
    )
    list(APPEND APP_SOURCES ${WINDOWS_SOURCES})
endif()

# Создаем исполняемый файл.
# На macOS автоматически создается .app Bundle.
add_executable(${PROJECT_NAME}
        ${APP_SOURCES}
)
target_include_directories(${PROJECT_NAME} PUBLIC
        ./include
)


find_library(COCOA_FRAMEWORK Cocoa HINTS /System/Library/Frameworks)
find_library(FOUNDATION_FRAMEWORK Foundation HINTS /System/Library/Frameworks)

# Условное добавление библиотек для каждой платформы.
if(APPLE)
    target_link_libraries(${PROJECT_NAME} PUBLIC
            ${APP_LINK_DIRS}
    )
elseif(UNIX)
    target_link_libraries(${PROJECT_NAME} PUBLIC
            X11
            ${APP_LINK_DIRS}
    )
endif()

# Установка свойств для удобства разработки
if (APPLE)
    set(CURRENT_BUILD_LIB_PATH "${CMAKE_SOURCE_DIR}/.build/${CMAKE_BUILD_TYPE}/lib")
    set(CURRENT_BUILD_BIN_PATH "${CMAKE_SOURCE_DIR}/.build/${CMAKE_BUILD_TYPE}/bin")
    # set(CURRENT_BUILD_LIB_PATH "${CMAKE_SOURCE_DIR}/.build/${CMAKE_BUILD_TYPE}/bin/Wudgine.Hull.app/Contents/lib")
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY "${CURRENT_BUILD_LIB_PATH}"
        ARCHIVE_OUTPUT_DIRECTORY "${CURRENT_BUILD_LIB_PATH}"
        RUNTIME_OUTPUT_DIRECTORY "${CURRENT_BUILD_BIN_PATH}"
)