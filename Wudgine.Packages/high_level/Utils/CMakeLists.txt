Library(Utils default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS tp::entt w:Debug
)

#Library(Utils Godot
#        SOURCES
#        src/**/*.cpp
#        PUBLIC_INCLUDE_DIRS
#        ./include
#        PRIVATE_LINK_LIBS
#        PUBLIC_LINK_LIBS Debug_Godot_STATIC tp::entt
#)

Executable(Utils_Tests default
        SOURCES
        tests/Tests.cpp
        PRIVATE_INCLUDE_DIRS
        PUBLIC_INCLUDE_DIRS
        PRIVATE_LINK_LIBS w:Utils
        PUBLIC_LINK_LIBS
)
