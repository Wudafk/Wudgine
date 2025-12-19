Library(Container default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
        w:Render w:RenderGraph w:Window
)
