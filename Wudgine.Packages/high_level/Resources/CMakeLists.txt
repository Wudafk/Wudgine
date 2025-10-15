Library(Resources default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
)

#Library(Resources Godot
#        SOURCES
#        src/**/*.cpp
#        PUBLIC_INCLUDE_DIRS
#        ./include
#        PRIVATE_LINK_LIBS
#        PUBLIC_LINK_LIBS
#)

Executable(Resources_Tests default
        SOURCES
        tests/Tests.cpp
        PRIVATE_INCLUDE_DIRS
        PUBLIC_INCLUDE_DIRS
        PRIVATE_LINK_LIBS Resources:SHARED
        PUBLIC_LINK_LIBS
)
    