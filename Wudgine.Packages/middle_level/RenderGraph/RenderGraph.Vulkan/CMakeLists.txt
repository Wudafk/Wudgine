Library(RenderGraph.Vulkan default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
        tp::glm w:Core w:Asset w:RenderGraph w:Render.Vulkan w:ECS w:Graphics
)
