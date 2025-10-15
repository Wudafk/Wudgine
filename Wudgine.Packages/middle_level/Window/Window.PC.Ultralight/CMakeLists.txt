#include(${CMAKE_SOURCE_DIR}/deps/Vulkan/Vulkan.cmake)
#include(${CMAKE_SOURCE_DIR}/deps/Metal/Metal.cmake)
#include(${CMAKE_SOURCE_DIR}/deps/glfw/glfw.cmake)

find_library(COCOA_FRAMEWORK Cocoa HINTS /System/Library/Frameworks)
find_library(FOUNDATION_FRAMEWORK Foundation HINTS /System/Library/Frameworks)

message(STATUS "CMAKE_SOURCE_DIR = ${CMAKE_SOURCE_DIR}")

set(LibraryName "Wudgine.Window.PC.Ultralight")
set(LibraryAliasName "w:Window.PC.Ultralight")

file(GLOB_RECURSE SOURCE_FILES "src/**/*.cpp")
add_library(${LibraryName} SHARED ${SOURCE_FILES})
target_include_directories(${LibraryName} PUBLIC ./include)
target_link_libraries(${LibraryName} PUBLIC tp::Metal tp::Ultralight w:Window tp::glfw w:Render.Vulkan

        ${COCOA_FRAMEWORK}
        ${FOUNDATION_FRAMEWORK}
)

#target_compile_definitions(${LibraryName} PUBLIC GODOT_BUILD=0)
target_compile_options(${LibraryName} PUBLIC -Wno-error)

#target_link_directories(${LibraryName} PRIVATE /System/Library/Frameworks)
#
#
#target_link_libraries(${LibraryName} PRIVATE
#        -framework Cocoa
#        -framework Foundation
#)
add_library("${LibraryAliasName}" ALIAS ${LibraryName})

# ===========

if (APPLE)
    set(CURRENT_BUILD_LIB_PATH "${CMAKE_SOURCE_DIR}/.build/${CMAKE_BUILD_TYPE}/lib")
    # set(CURRENT_BUILD_LIB_PATH "${CMAKE_SOURCE_DIR}/.build/${CMAKE_BUILD_TYPE}/bin/Wudgine.Hull.app/Contents/lib")
endif()

set_target_properties(${LibraryName} PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY "${CURRENT_BUILD_LIB_PATH}"
        ARCHIVE_OUTPUT_DIRECTORY "${CURRENT_BUILD_LIB_PATH}"
)
message(STATUS "CURRENT_BUILD_LIB_PATH = ${CURRENT_BUILD_LIB_PATH}")
#install(TARGETS ${LibraryName}
#        DESTINATION ${CURRENT_BUILD_LIBRARIES_PATH})

# ===========