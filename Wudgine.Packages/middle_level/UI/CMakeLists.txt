Library(UI default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
        tp::Ultralight
        w:Window
        w:JSBridge.Ultralight
        w:Utils
        w:Render
)
