Library(Render default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
        w:Core w:Math w:Asset w:Asset.Material w:Asset.Mesh
)
