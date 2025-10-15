RequireThirdParty(tp::enet)

Library(Network default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
        tp::enet
        w:Debug
        w:ECS
        w:Gameplay
)
add_library(w:Network ALIAS Network_default_SHARED)

#Library(Network Godot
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

Executable(Network_Tests default
        SOURCES
        tests/Tests.cpp
        PUBLIC_INCLUDE_DIRS
        PRIVATE_LINK_LIBS w:Network
        PUBLIC_LINK_LIBS
)