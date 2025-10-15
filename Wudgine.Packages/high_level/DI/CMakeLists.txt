Library(DI default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
        Debug_default_SHARED
        COMPILE_OPTIONS
        -frtti
)
add_library(w:DI ALIAS DI_default_SHARED)

#Library(DI Godot
#        SOURCES
#        src/**/*.cpp
#        PUBLIC_INCLUDE_DIRS
#        ./include
#        PRIVATE_LINK_LIBS
#        PUBLIC_LINK_LIBS
#        Debug_Godot_STATIC
#)

Executable(DI_Tests default
        SOURCES
        tests/Tests.cpp
        PUBLIC_INCLUDE_DIRS
        PRIVATE_LINK_LIBS w:DI
        PUBLIC_LINK_LIBS
)
