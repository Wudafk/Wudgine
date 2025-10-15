# glfw.cmake

set(GLFW_ROOT "${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.glfw.source")

# Создаем интерфейсную библиотеку
add_library(GlfwInterface INTERFACE)

# Указываем путь к заголовочным файлам
target_include_directories(GlfwInterface INTERFACE
        ${GLFW_ROOT}/include
)

# Принудительно линкуем с библиотеками GLFW (для каждой ОС свои)
if (WIN32)
    # Пример для Windows
    target_link_libraries(GlfwInterface INTERFACE "path/to/glfw.lib")
elseif (APPLE)
    # Исправленный пример для macOS
    target_link_libraries(GlfwInterface INTERFACE
            "${GLFW_ROOT}/install/lib/libglfw3.a" # Убедитесь, что это правильный путь
            "-framework Cocoa -framework OpenGL -framework IOKit -framework CoreVideo -framework CoreFoundation"
    )

    # ... (ваш существующий код)
    # Пример для macOS
#    target_link_libraries(GlfwInterface INTERFACE "-framework Cocoa -framework OpenGL -framework IOKit -framework CoreVideo -framework CoreFoundation")
else()
    # Пример для Linux
    target_link_libraries(GlfwInterface INTERFACE glfw x11 GL rt m pthread)
endif()

add_library(tp::glfw ALIAS GlfwInterface)