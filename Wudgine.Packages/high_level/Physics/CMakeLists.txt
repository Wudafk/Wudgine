RequireThirdParty(tp::entt)

Library(Physics default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS w:DI tp::entt
)
add_library(w:Physics ALIAS Physics_default_SHARED)

#Library(Physics Godot
#        SOURCES
#        src/**/*.cpp
#        PUBLIC_INCLUDE_DIRS
#        ./include
#        PRIVATE_LINK_LIBS
#        PUBLIC_LINK_LIBS
#        DI:STATIC
#        tp::entt
#)

Executable(Physics_Tests default
        SOURCES
        tests/Tests.cpp
        PRIVATE_INCLUDE_DIRS
        PUBLIC_INCLUDE_DIRS
        PRIVATE_LINK_LIBS w:Physics
        PUBLIC_LINK_LIBS
)
