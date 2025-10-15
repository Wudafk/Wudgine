Library(Asset.Setup default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
        w:Asset.Texture w:Asset.Shader w:Asset.Material w:Asset.Mesh
)
