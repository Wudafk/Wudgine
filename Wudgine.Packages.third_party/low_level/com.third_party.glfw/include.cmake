# glfw.cmake


set(GLFW_VERSION "3.3.8")
if (NOT DEFINED DEPENDENCY_INSTALL_FOLDER_NAME)
    set(DEPENDENCY_INSTALL_FOLDER_NAME "install")
endif()


set(GLFW_ROOT "${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.glfw.${DEPENDENCY_INSTALL_FOLDER_NAME}@${GLFW_VERSION}")

# Создаем интерфейсную библиотеку
add_library(GlfwInterface INTERFACE)

# Указываем путь к заголовочным файлам
target_include_directories(GlfwInterface INTERFACE
        ${GLFW_ROOT}/include
)

# Принудительно линкуем с библиотеками GLFW (для каждой ОС свои)
if (WIN32)
    # Определите путь к скомпилированной библиотеке GLFW
    # Предполагается, что вы скомпилировали libglfw3.a для Windows/MinGW
    set(GLFW_STATIC_LIB_PATH "${GLFW_ROOT}/install/lib/libglfw3.a")

#    # Системные зависимости Windows, необходимые для GLFW
#    set(GLFW_WIN_LIBS
#            kernel32
#            user32
#            gdi32
#            winspool
#            shell32
#            ole32
#            oleaut32
#            uuid
#            comdlg32
#            advapi32
#    )

    target_link_libraries(GlfwInterface INTERFACE
            "${GLFW_STATIC_LIB_PATH}"
            ${GLFW_WIN_LIBS}
    )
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