Library(MultiplayerGateway default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
)
add_library(w:MultiplayerGateway ALIAS MultiplayerGateway_default_SHARED)

#Library(MultiplayerGateway Godot
#        SOURCES
#        src/**/*.cpp
#        PUBLIC_INCLUDE_DIRS
#        ./include
#        PRIVATE_LINK_LIBS
#        PUBLIC_LINK_LIBS
#)

Executable(MultiplayerGateway_Tests default
        SOURCES
        tests/Tests.cpp
        PUBLIC_INCLUDE_DIRS
        PRIVATE_LINK_LIBS w:MultiplayerGateway
        PUBLIC_LINK_LIBS
)