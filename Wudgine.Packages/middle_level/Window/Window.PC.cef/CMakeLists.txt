include(${CMAKE_SOURCE_DIR}/deps/Metal/Metal.cmake)

message(STATUS "CMAKE_SOURCE_DIR = ${CMAKE_SOURCE_DIR}")

set(LibraryName "Wudgine.Window.PC")
set(LibraryAliasName "w:Window.PC")

file(GLOB_RECURSE SOURCE_FILES "src/**/*.cpp" "src/**/*.mm")
add_library(${LibraryName} SHARED ${SOURCE_FILES})
target_include_directories(${LibraryName} PUBLIC ./include)
target_link_libraries(${LibraryName} PUBLIC tp::Metal w:Window)
#target_compile_definitions(${LibraryName} PUBLIC GODOT_BUILD=0)
target_compile_options(${LibraryName} PUBLIC -Wno-error)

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