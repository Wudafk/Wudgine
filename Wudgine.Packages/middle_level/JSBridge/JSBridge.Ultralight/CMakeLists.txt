Library(JSBridge.Ultralight default
        SOURCES
        src/**/*.cpp
        PRIVATE_INCLUDE_DIRS
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
        tp::entt tp::Ultralight w:ECS w:Gameplay w:Shell w:HubCLIAPI
)
