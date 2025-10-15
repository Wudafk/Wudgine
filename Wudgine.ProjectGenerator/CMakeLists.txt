# /корень_проекта/Library/CMakeLists.txt

cmake_minimum_required(VERSION 3.19 FATAL_ERROR)
cmake_policy(SET CMP0140 NEW)
# Называем проект. PROJECT_SOURCE_DIR будет указывать на /корень_проекта/Library
project("Wudgine.ProjectGenerator" VERSION 1.0)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_C_STANDARD 11) # Or 99, 17, etc., depending on your needs
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_OSX_DEPLOYMENT_TARGET  12.0)

add_compile_options(-w)

# ===========

set(LibraryName "wpg")

add_executable(${LibraryName} "src/main.cpp")
target_include_directories(${LibraryName} PUBLIC ./include)
#target_link_libraries(${LibraryName} PUBLIC tp::nlohmann_json)
target_compile_options(${LibraryName} PUBLIC -Wno-error)

# ===========

if (APPLE)
    set(LIBRARY_ROOT_PATH "${CMAKE_CURRENT_SOURCE_DIR}/.library")
    set(WUDGINE_SDK_ROOT_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../Wudgine.SDK")
    set(CURRENT_BUILD_BIN_PATH "${WUDGINE_SDK_ROOT_PATH}")
    set(CURRENT_BUILD_LIB_PATH "${WUDGINE_SDK_ROOT_PATH}/lib")
endif()

set_target_properties(${LibraryName} PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY "${CURRENT_BUILD_LIB_PATH}"
        ARCHIVE_OUTPUT_DIRECTORY "${CURRENT_BUILD_LIB_PATH}"
        RUNTIME_OUTPUT_DIRECTORY "${CURRENT_BUILD_BIN_PATH}"
)

# ===========