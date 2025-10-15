Library(Asset.Material default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
        tp::nlohmann_json tp::glm w:Asset w:Asset.Texture w:Asset.Shader
)
