# Ultralight.cmake

set(ULTRALIGHT_SDK_ROOT "${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.ultralight.install@main")

# Создаем интерфейсную библиотеку.
add_library(UltralightInterface INTERFACE)

# Добавляем путь к заголовочным файлам Ultralight.
# Они должны быть одинаковыми для всех платформ.
set(Ultralight_INCLUDE_DIRS "${ULTRALIGHT_SDK_ROOT}/include")
target_include_directories(UltralightInterface INTERFACE
        ${Ultralight_INCLUDE_DIRS}
)

#set(UL_PLATFORM "windows")

# Используем платформенные проверки для линковки правильных библиотек.
#if(UL_PLATFORM MATCHES "macos")
if (APPLE)
    # Линковка для macOS
    set(Ultralight_LIBRARIES "${ULTRALIGHT_SDK_ROOT}/bin")
    target_link_libraries(UltralightInterface INTERFACE
            ${Ultralight_LIBRARIES}/libUltralightCore.dylib
            ${Ultralight_LIBRARIES}/libUltralight.dylib
            ${Ultralight_LIBRARIES}/libAppCore.dylib
            ${Ultralight_LIBRARIES}/libWebCore.dylib
    )
#elseif(UL_PLATFORM MATCHES "windows")
elseif (WIN32)
    # Линковка для Windows
    set(Ultralight_LIBRARIES "${ULTRALIGHT_SDK_ROOT}/bin")
    target_link_libraries(UltralightInterface INTERFACE
            ${Ultralight_LIBRARIES}/UltralightCore.lib
            ${Ultralight_LIBRARIES}/Ultralight.lib
            ${Ultralight_LIBRARIES}/AppCore.lib
            ${Ultralight_LIBRARIES}/WebCore.lib
            # Дополнительные зависимости для Windows
            ws2_32.lib
            gdi32.lib
            ole32.lib
            oleaut32.lib
            winmm.lib
            dbghelp.lib
    )
elseif (UNIX AND NOT APPLE)
    # Линковка для Linux
    set(Ultralight_LIBRARIES "${ULTRALIGHT_SDK_ROOT}/bin")
    target_link_libraries(UltralightInterface INTERFACE
            ${Ultralight_LIBRARIES}/libUltralightCore.so
            ${Ultralight_LIBRARIES}/libUltralight.so
            ${Ultralight_LIBRARIES}/libAppCore.so
            ${Ultralight_LIBRARIES}/libWebCore.dylib
            -lgtk-3
            -lpangocairo-1.0
            -lgio-2.0
    )
endif()

# Создаем удобный алиас для библиотеки
add_library(tp::Ultralight ALIAS UltralightInterface)