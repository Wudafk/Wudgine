Library(Hull default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
        tp::glfw
        tp::Ultralight
        w:Window
        w:Window.PC.Ultralight
        w:Shell
        w:JSBridge.Ultralight
)
add_library(w:Hull ALIAS Hull_default_SHARED)