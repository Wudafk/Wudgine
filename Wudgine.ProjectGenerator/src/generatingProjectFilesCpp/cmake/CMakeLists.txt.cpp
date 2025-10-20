#include <map>
#include <string>

const std::map<std::string, std::string> CMakeLists_txt = {
    {
        "projectRelativeDirPath", ".library/.cmake/CMakeLists.txt"
    },
    {
        "content", R"raw(
# ===================================================================
# CMakeLists.txt (Основной файл конфигурации)
# ===================================================================

macro(_include arg)
    include(${arg})
    if (EXISTS ${CMAKE_SOURCE_DIR}/cmake/${arg})
        include(${CMAKE_SOURCE_DIR}/cmake/${arg})
    endif()
endmacro()

include(environment.cmake)
include(settings.cmake)
include(processSettings.cmake)

cmake_policy(SET CMP0140 NEW)
cmake_minimum_required(VERSION 3.20 FATAL_ERROR)
project("${ProjectName}" VERSION 1.0)

include(platform.cmake)

# --- Опции и переменные проекта ---
#set(CMAKE_INSTALL_PREFIX "${CMAKE_SOURCE_DIR}/build/${CMAKE_BUILD_TYPE}/${platformName}")

# --- Настройки компилятора ---
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_OSX_DEPLOYMENT_TARGET 12.0)
add_compile_options(-w)

# ===
# --- Определение исполняемой цели ---
# ===


# --- Определение исполняемого файла (Target) ---
file(GLOB_RECURSE PROJECT_SOURCES "${CMAKE_SOURCE_DIR}/assets/**/*.cpp")
if(PROJECT_SOURCES)
    add_executable(${ProjectTarget} ${PROJECT_SOURCES})
else()
    add_executable(${ProjectTarget} "${CMAKE_SOURCE_DIR}/.library/.cmake/mainEmpty.cpp")
endif()

# --- Настройка путей вывода ---
_include(output.cmake)
include(outputApply.cmake)

# --- Управление зависимостями ---
include(methods.cmake)
add_library(WudgineProjectPackages INTERFACE) # Библиотека-агрегатор для зависимостей
include(includeDeps.cmake)
include(linkLibs.cmake)

# --- Настройка путей и библиотек для цели ---
target_include_directories(
        ${ProjectTarget}
        PUBLIC
        "${CMAKE_SOURCE_DIR}/assets"
)

target_link_libraries(
        ${ProjectTarget}
        PUBLIC
        WudgineProjectPackages
)

# --- Wudgine Project Builder Integration ---
if(DEFINED GENERATED_BUILD_SCRIPT AND EXISTS "${GENERATED_BUILD_SCRIPT}")
    message(STATUS "Including dynamically generated build logic from: ${GENERATED_BUILD_SCRIPT}")
    include(${GENERATED_BUILD_SCRIPT})
else()
    #    message(FATAL_ERROR "Build logic file was not provided. Please run configuration via the C++ builder application.")
endif()
# --- End Wudgine Project Builder Integration ---

)raw"
    }
};
