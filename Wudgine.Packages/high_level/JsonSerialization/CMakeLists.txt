Library(JsonSerialization default
        SOURCES
        src/**/*.cpp
        PRIVATE_INCLUDE_DIRS
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS w:Debug w:Utils w:DI w:ECS w:Gameplay tp::nlohmann_json tp::entt tp::JoltPhysics
)

#Library(JsonSerialization Godot
#        SOURCES
#        src/**/*.cpp
#        PRIVATE_INCLUDE_DIRS
#        PUBLIC_INCLUDE_DIRS
#        ./include
#        PRIVATE_LINK_LIBS
#        PUBLIC_LINK_LIBS Debug:STATIC Utils:STATIC DI:STATIC ECS:STATIC Gameplay:STATIC tp::nlohmann_json tp::entt
#)

Executable(JsonSerialization_Tests default
        SOURCES
        tests/Tests.cpp
        PRIVATE_INCLUDE_DIRS
        PUBLIC_INCLUDE_DIRS
        PRIVATE_LINK_LIBS w:JsonSerialization
        PUBLIC_LINK_LIBS
)
