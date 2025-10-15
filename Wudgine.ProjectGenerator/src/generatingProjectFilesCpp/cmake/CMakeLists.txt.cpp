#include <map>
#include <string>

const std::map<std::string, std::string> CMakeLists_txt = {
    {
        "projectRelativeDirPath", ".library/.cmake/CMakeLists.txt"
    },
    {
        "content", R"raw(

# /корень_проекта/.library/cmake/CMakeLists.txt

include(environment.cmake)
include(project.cmake)

cmake_policy(SET CMP0140 NEW)
cmake_minimum_required(VERSION 3.20 FATAL_ERROR)
project("${ProjectName}" VERSION 1.0)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_C_STANDARD 11) # Or 99, 17, etc., depending on your needs
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_OSX_DEPLOYMENT_TARGET  12.0)

add_compile_options(-w)

# ===========

set(CMAKE_BINARY_DIR "${CMAKE_SOURCE_DIR}/build/${CMAKE_BUILD_TYPE}") # Предполагаем, что 'build' находится в корне проекта

include(methods.cmake)

include(includeDeps.cmake)

#==

# Создаем интерфейсную библиотеку-агрегатор
add_library(WudgineProjectPackages INTERFACE)

# 1. Применяем пути к заголовкам
target_include_directories(
        WudgineProjectPackages
        INTERFACE
        ${WUDGINE_PACKAGES_INCLUDE_PATHS} # CMake корректно развернет список
)

message(STATUS "WUDGINE_PACKAGES_INCLUDE_PATHS = ${WUDGINE_PACKAGES_INCLUDE_PATHS}")

# 2. Применяем библиотеки (бинарные файлы)
set_target_properties(WudgineProjectPackages PROPERTIES
        INTERFACE_LINK_LIBS
        "${WUDGINE_PACKAGES_LINK_LIBS}" # Передаем список библиотек для линковщика
)

string(REPLACE " " "_" TargetName "${ProjectName}")

file(GLOB_RECURSE PROJECT_SOURCES "${CMAKE_SOURCE_DIR}/assets/**/*.cpp")
add_executable(${TargetName} ${PROJECT_SOURCES})

target_include_directories(
        ${TargetName}
        PUBLIC
        "${CMAKE_SOURCE_DIR}/assets"
)

target_link_libraries(
        ${TargetName}
        PUBLIC
        WudgineProjectPackages
)

#===


set_target_properties(${TargetName} PROPERTIES
        # Путь для Debug
        RUNTIME_OUTPUT_DIRECTORY_DEBUG    "${CMAKE_BINARY_DIR}/bin"
        # Путь для Release
        RUNTIME_OUTPUT_DIRECTORY_RELEASE  "${CMAKE_BINARY_DIR}/bin"
        # Путь для других конфигураций (если используете)
        RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${CMAKE_BINARY_DIR}/bin"
)

# 3. Переопределяем путь для динамических и статических библиотек (Libraries/Archives)
# Они будут идти в папку /lib/ ОТНОСИТЕЛЬНО папки сборки.
set(LIB_OUTPUT_DIR "${CMAKE_BINARY_DIR}/lib")

set_target_properties(${TargetName} PROPERTIES
        # Для динамических библиотек
        LIBRARY_OUTPUT_DIRECTORY_DEBUG    "${LIB_OUTPUT_DIR}"
        LIBRARY_OUTPUT_DIRECTORY_RELEASE  "${LIB_OUTPUT_DIR}"

        # Для статических библиотек
        ARCHIVE_OUTPUT_DIRECTORY_DEBUG    "${LIB_OUTPUT_DIR}"
        ARCHIVE_OUTPUT_DIRECTORY_RELEASE  "${LIB_OUTPUT_DIR}"
)

include(linkLibs.cmake)

)raw"
    }
};
