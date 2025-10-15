
# Godot-cpp
set(GODOT_CPP_ROOT "${DEPS_SOURCES_DIR}/godot-cpp" CACHE PATH "Path to the godot-cpp repository root")
set(GODOT_CPP_LIB_DIR "${CMAKE_SOURCE_DIR}/bin")
set(GODOT_CPP_BUILD_ROOT "${CMAKE_SOURCE_DIR}/build/third_party/godot-cpp" CACHE PATH "Path to the godot-cpp build root")

set(BUILD_SHARED_LIBS ON CACHE BOOL "Build Godot-CPP as a shared library" FORCE)

set(GODOTCPP_BUILD_TYPE SHARED CACHE STRING "" FORCE)

add_subdirectory(${GODOT_CPP_ROOT} "${CMAKE_CURRENT_BINARY_DIR}/godot-cpp")

get_target_property(GODOT_CPP_TYPE godot-cpp TYPE)
#message(STATUS "Godot-cpp target type: ${GODOT_CPP_TYPE}") # Должен быть SHARED_LIBRARY

target_compile_options(godot-cpp PRIVATE
        -Wno-unused-parameter
        -Wno-missing-field-initializers
)

set(GODOT_CPP_ROOT "${CMAKE_SOURCE_DIR}/third_party/godot-cpp" CACHE PATH "Path to the godot-cpp repository root")
set(GODOT_CPP_LIB_DIR "${CMAKE_SOURCE_DIR}/bin")
set(GODOT_CPP_BUILD_ROOT "${CMAKE_SOURCE_DIR}/build/third_party/godot-cpp" CACHE PATH "Path to the godot-cpp build root")

set(BUILD_SHARED_LIBS ON CACHE BOOL "Build Godot-CPP as a shared library" FORCE)

#set(GODOT_CPP_SHARED_LIB "${CMAKE_SOURCE_DIR}/build/third_party/godot-cpp/libgodot-cpp.macos.template_debug.arm64.dylib")

set(GODOTCPP_BUILD_TYPE SHARED CACHE STRING "" FORCE)

get_target_property(GODOT_CPP_TYPE godot-cpp TYPE)

target_compile_options(godot-cpp PRIVATE
        -Wno-unused-parameter
        -Wno-missing-field-initializers
)

set(GDE_OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/bin/gdextension/${CMAKE_BUILD_TYPE_LOWER}")

set(PROJECT_BINARY_ROOT_DIR "${CMAKE_BINARY_DIR}/bin/${CMAKE_BUILD_TYPE_LOWER}")
set(ARCHIVE_OUTPUT_ROOT_DIR "${PROJECT_BINARY_ROOT_DIR}/lib")
set(LIBRARY_OUTPUT_ROOT_DIR "${PROJECT_BINARY_ROOT_DIR}/lib")
set(RUNTIME_OUTPUT_ROOT_DIR "${PROJECT_BINARY_ROOT_DIR}/bin")
set(GODOT_GDE_OUTPUT_DIR    "${PROJECT_BINARY_ROOT_DIR}/godot_extensions")

add_library(tp::godot_cpp ALIAS godot-cpp)