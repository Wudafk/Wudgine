RequireThirdParty(tp::entt)

Library(Utils default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS Debug_default_SHARED tp::entt
)
add_library(w:Utils ALIAS Utils_default_SHARED)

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
        PRIVATE_LINK_LIBS Utils_default_SHARED
        PUBLIC_LINK_LIBS
)
