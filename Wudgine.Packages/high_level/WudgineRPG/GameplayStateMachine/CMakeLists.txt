Library(GameplayStateMachine default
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
add_library(w:GameplayStateMachine ALIAS GameplayStateMachine_default_SHARED)


#Library(GameplayStateMachine Godot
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

Executable(GameplayStateMachine_Tests default
        SOURCES
        tests/Tests.cpp
        PUBLIC_INCLUDE_DIRS
        PRIVATE_LINK_LIBS GameplayStateMachine
        PUBLIC_LINK_LIBS
)