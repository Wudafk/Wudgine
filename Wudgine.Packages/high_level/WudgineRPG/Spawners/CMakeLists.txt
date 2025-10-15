Library(Spawners default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
        tp::enet
        Debug
        ECS
        Gameplay
)
add_library(w:Spawners ALIAS Spawners_default_SHARED)

#Library(Spawners Godot
#        SOURCES
#        src/**/*.cpp
#        PUBLIC_INCLUDE_DIRS
#        ./include
#        PRIVATE_LINK_LIBS
#        PUBLIC_LINK_LIBS
#        tp::enet
#        Debug:STATIC
#        ECS:STATIC
#        Gameplay:STATIC
#)

Executable(Spawners_Tests default
        SOURCES
        tests/Tests.cpp
        PUBLIC_INCLUDE_DIRS
        PRIVATE_LINK_LIBS Spawners
        PUBLIC_LINK_LIBS
)
