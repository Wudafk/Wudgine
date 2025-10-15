RequireThirdParty(tp::entt)

Library(Gameplay default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
        tp::entt
        w:Core
        w:Math
        w:ECS
)
#//TODO:
target_sources(Gameplay_default_SHARED PRIVATE
        "src/Gameplay/Library/LibraryModule.cpp"
        "src/Gameplay/PositionMetadata.cpp"
)
add_library(w:Gameplay ALIAS Gameplay_default_SHARED)
#Library(Gameplay Godot
#        SOURCES
#        src/**/*.cpp
#        PUBLIC_INCLUDE_DIRS
#        ./include
#        PRIVATE_LINK_LIBS
#        PUBLIC_LINK_LIBS
#        ECS:STATIC
#)

#Executable(Gameplay_Tests default
#        SOURCES
#        tests/Tests.cpp
#        PRIVATE_INCLUDE_DIRS
#        PUBLIC_INCLUDE_DIRS
#        PRIVATE_LINK_LIBS w:Gameplay
#        PUBLIC_LINK_LIBS
#)

