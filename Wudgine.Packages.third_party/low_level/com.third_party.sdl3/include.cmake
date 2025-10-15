# SDL3.cmake
# Определяет интерфейсную библиотеку для SDL3, собранной из исходников.

add_library(SDL3Interface INTERFACE)

set(SDL_ROOT "${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.sdl.source")

set(SDL_INSTALL_ROOT "${SDL_ROOT}/install")

# 1. Пути к заголовочным файлам
# SDL3 устанавливает заголовки в подпапку 'SDL3'
target_include_directories(SDL3Interface INTERFACE
        ${SDL_INSTALL_ROOT}/include/SDL3
)

# 2. Подключение библиотек
target_link_libraries(SDL3Interface INTERFACE
        # Статическая библиотека SDL3
        ${SDL_INSTALL_ROOT}/lib/libSDL3.a

        # Системные зависимости, необходимые для статической линковки SDL3 (платформо-зависимые)

        # Для Linux/Windows:
        $<$<OR:$<TARGET_OS:Windows>,$<TARGET_OS:Linux>>:
        -lpthread
        -ldl
        >

        # Для macOS (Metal, Cocoa, Audio):
        $<$<TARGET_OS:macOS>:
        -framework Cocoa
        -framework IOKit
        -framework CoreVideo
        -framework Metal
        -framework AudioToolbox
        -framework CoreAudio
        >
)

add_library(tp::SDL ALIAS SDL3Interface)
