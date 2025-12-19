Library(Graphics default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
        w:ECS w:Render w:RenderGraph w:Gameplay w:UI w:Window
)
