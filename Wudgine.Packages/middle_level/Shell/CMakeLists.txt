
#if (${BUILD_EDITOR})
#    set(COMPILE_DEFINITIONS BUILD_EDITOR=1 BUILD_RUNTIME=0)
#else()
    set(COMPILE_DEFINITIONS BUILD_EDITOR=0 BUILD_RUNTIME=1)
#endif ()

Library(Shell default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
        w:Window w:Runtime w:Render.Vulkan w:RenderGraph.Vulkan
        COMPILE_DEFINITIONS
        ${COMPILE_DEFINITIONS}
)
