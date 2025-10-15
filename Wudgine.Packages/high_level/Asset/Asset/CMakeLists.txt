Library(Asset default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
        tp::nlohmann_json w:Asset.Types w:Debug w:DI tp::stb_image tp::tinygltf
)