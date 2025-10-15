Library(InterestManagement default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
        tp::enet
        Debug
        ECS
        Gameplay
)
add_library(w:InterestManagement ALIAS InterestManagement_default_SHARED)

#Library(InterestManagement Godot
#        SOURCES
#        src/**/*.cpp
#        PUBLIC_INCLUDE_DIRS
#        ./include
#        PRIVATE_LINK_LIBS
#        PUBLIC_LINK_LIBS
#        tp::enet
#        Debug:STATIC
#        ECS:STATIC
#        Gameplay:STATIC
#)

Executable(InterestManagement_Tests default
        SOURCES
        tests/Tests.cpp
        PUBLIC_INCLUDE_DIRS
        PRIVATE_LINK_LIBS InterestManagement
        PUBLIC_LINK_LIBS
)