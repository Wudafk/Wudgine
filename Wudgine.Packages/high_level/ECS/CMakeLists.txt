RequireThirdParty(tp::entt)
RequireThirdParty(tp::JoltPhysics)
RequireThirdParty(tp::nlohmann_json)

Library(ECS default
        SOURCES
        src/**/*.cpp
        src/ECS/Library/LibraryModule.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
        tp::entt
        tp::JoltPhysics
        tp::nlohmann_json
        w:Core
        w:Math
        w:DI
        w:Debug
        w:Utils
)
add_library(w:ECS ALIAS ECS_default_SHARED)
#target_link_libraries(ECS_default_SHARED PUBLIC c++23)
#Library(ECS Godot
#        SOURCES
#        src/**/*.cpp
#        PUBLIC_DIRS
#        ./include
#        PRIVATE_LIBS
#        PUBLIC_LIBS
#        DI:STATIC
#        Debug:STATIC
#        tp::entt
#        tp::JoltPhysics
#        tp::nlohmann_json
#        Utils:STATIC
#)

Executable(ECS_Tests default
        SOURCES
        tests/Tests.cpp
        PUBLIC_INCLUDE_DIRS
        PRIVATE_LINK_LIBS w:ECS
        PUBLIC_LINK_LIBS
)
