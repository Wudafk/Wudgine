if(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    find_library(COCOA_FRAMEWORK Cocoa HINTS /System/Library/Frameworks)
    find_library(FOUNDATION_FRAMEWORK Foundation HINTS /System/Library/Frameworks)

    set(PUBLIC_LINK_LIBS tp::Metal tp::Ultralight w:Window tp::glfw w:Render.Vulkan w:ECS w:Graphics)
else ()
    set(PUBLIC_LINK_LIBS tp::Ultralight w:Window tp::glfw w:Render.Vulkan w:ECS w:Graphics)
endif ()

Library(Window.PC.Ultralight default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
        ${PUBLIC_LINK_LIBS}
        ${COCOA_FRAMEWORK}
        ${FOUNDATION_FRAMEWORK}
)
