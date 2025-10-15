Library(Engine default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
#        tp::enet
        w:Debug
        w:DI
        w:ECS
        w:Gameplay
        w:JsonSerialization
        w:Network
)
add_library(w:Engine ALIAS Engine_default_SHARED)


#Library(Wudgine Godot
#        SOURCES
#        src/**/*.cpp
#        PUBLIC_INCLUDE_DIRS
#        ./include
#        PRIVATE_LINK_LIBS
#        PUBLIC_LINK_LIBS
#        tp::enet
#        Debug:STATIC
#        DI:STATIC
#        ECS:STATIC
#        Gameplay:STATIC
#        JsonSerialization:STATIC
#        Network:STATIC
#)
#UseLibrary(Wudgine default SHARED)

#Executable(Wudgine_Tests default
#        SOURCES
#        tests/Tests.cpp
#        INCLUDE_DIRS
#        PRIVATE_LINK_LIBS Wudgine:SHARED
#        PUBLIC_LINK_LIBS
#)
