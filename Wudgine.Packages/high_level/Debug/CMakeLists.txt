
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