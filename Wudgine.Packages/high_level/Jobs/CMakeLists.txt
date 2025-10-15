Library(Jobs default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
        DI:SHARED
        Debug:SHARED
        Utils:SHARED
)

#Library(Jobs Godot
#        SOURCES
#        src/**/*.cpp
#        PUBLIC_INCLUDE_DIRS
#        ./include
#        PRIVATE_LINK_LIBS
#        PUBLIC_LINK_LIBS
#        DI:STATIC
#        Debug:STATIC
#        Utils:STATIC
#)

Executable(Jobs_Tests default
        SOURCES
        tests/Tests.cpp
        PUBLIC_INCLUDE_DIRS
        PRIVATE_LINK_LIBS Jobs:SHARED
        PUBLIC_LINK_LIBS
)
