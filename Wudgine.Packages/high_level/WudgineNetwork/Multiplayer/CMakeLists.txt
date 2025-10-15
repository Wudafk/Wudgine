Library(Multiplayer default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
)
add_library(w:Multiplayer ALIAS Multiplayer_default_SHARED)

#Library(Multiplayer Godot
#        SOURCES
#        src/**/*.cpp
#        PUBLIC_INCLUDE_DIRS
#        ./include
#        PRIVATE_LINK_LIBS
#        PUBLIC_LINK_LIBS
#)

Executable(Multiplayer_Tests default
        SOURCES
        tests/Tests.cpp
        PUBLIC_INCLUDE_DIRS
        PRIVATE_LINK_LIBS w:Multiplayer
        PUBLIC_LINK_LIBS
)