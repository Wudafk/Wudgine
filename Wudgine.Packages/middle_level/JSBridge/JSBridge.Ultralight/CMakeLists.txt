#set(DEPS_SOURCES_DIR ${PROJECT_SOURCE_DIR}/modules/Wudgine/.wudgine/.deps)
#include(${PROJECT_SOURCE_DIR}/modules/Wudgine/deps/entt/entt.cmake)

find_library(COCOA_FRAMEWORK Cocoa HINTS /System/Library/Frameworks)
find_library(FOUNDATION_FRAMEWORK Foundation HINTS /System/Library/Frameworks)

message(STATUS "CMAKE_SOURCE_DIR = ${CMAKE_SOURCE_DIR}")

set(LibraryName "Wudgine.JSBridge.Ultralight")
set(LibraryAliasName "w:JSBridge.Ultralight")

file(GLOB_RECURSE SOURCE_FILES "src/**/*.cpp" "src/**/*.mm" "src/Wudgine.JSBridge/Library/LibraryModule.cpp")
#file(GLOB_RECURSE SOURCE_FILES "src/**/*.cpp" "src/**/*.mm")
add_library(${LibraryName} SHARED ${SOURCE_FILES})
target_include_directories(${LibraryName} PUBLIC ./include)
target_link_libraries(${LibraryName} PUBLIC tp::entt tp::Ultralight w:ECS w:Gameplay w:Shell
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