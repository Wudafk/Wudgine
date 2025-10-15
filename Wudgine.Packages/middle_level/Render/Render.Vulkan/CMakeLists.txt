Library(Render.Vulkan default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
        tp::Vulkan tp::stb_image w:Debug w:Core w:RenderGraph w:Render w:Asset w:Math w:Asset.Shader
)
