Library(Runtime default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
        w:Debug w:ECS w:Container w:Graphics w:Render w:RenderGraph w:Engine w:Asset w:Asset.Setup
)
