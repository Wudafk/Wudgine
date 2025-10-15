#include(${PROJECT_SOURCE_DIR}/deps/magic_enum/magic_enum.cmake)
RequireThirdParty(tp::magic_enum)

#file(GLOB_RECURSE SOURCE_FILES "src/*.cpp")
#add_library(Debug_default_SHARED ${SOURCE_FILES})
#target_include_directories(Debug_default_SHARED PUBLIC ./include)
#target_link_libraries(Debug_default_SHARED PUBLIC tp::magic_enum)
#target_compile_definitions(Debug_default_SHARED PUBLIC GODOT_BUILD=0)
#target_compile_options(Debug_default_SHARED PUBLIC -Wno-error)

#add_library(w:Debug ALIAS Debug_default_SHARED)

Library(Debug default
        SOURCES
        src/**/*.cpp
        PRIVATE_INCLUDE_DIRS
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_DIRS
        PUBLIC_LINK_DIRS
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS tp::magic_enum
        COMPILE_DEFINITIONS GODOT_BUILD=0 W_DEBUG_BUILD=1
)
add_library(w:Debug ALIAS Debug_default_SHARED)

#
#Library(Debug Godot STATIC
#        SOURCES
#        src/**/*.cpp
#        PRIVATE_INCLUDE_DIRS
#        PUBLIC_INCLUDE_DIRS
#        ./include
#        PRIVATE_LINK_DIRS
#        PUBLIC_LINK_DIRS
#        PRIVATE_LINK_LIBS
#        PUBLIC_LINK_LIBS tp::magic_enum tp::godot_cpp
#        COMPILE_DEFINITIONS GODOT_BUILD=1
#)
#
#Executable(DebugTests default
#        SOURCES
#        tests/Tests.cpp
#        PRIVATE_INCLUDE_DIRS
#        PUBLIC_INCLUDE_DIRS
#        PRIVATE_LINK_DIRS
#        PUBLIC_LINK_DIRS
#        PRIVATE_LINK_LIBS Debug:SHARED
#        PUBLIC_LINK_LIBS
#)