#include(${CMAKE_SOURCE_DIR}/deps/Metal/Metal.cmake)
#include(${CMAKE_SOURCE_DIR}/deps/Vulkan/Vulkan.cmake)
#
#add_library(WudgineHullInterface INTERFACE)
#
#target_link_libraries(WudgineHullInterface INTERFACE
#        tp::Vulkan
#        tp::Metal
#        Debug_default_SHARED
#)
#
#add_library(Wudgine::Hull ALIAS WudgineHullInterface)

# В вашем главном CMakeLists.txt

# Добавляем опцию для включения редакторской сборки.
# По умолчанию она отключена.
option(BUILD_EDITOR "Build the editor version of the application" OFF)

# ... (остальной код для ваших библиотек и исполняемых файлов)

# Создаем наш единственный исполняемый файл
#add_executable(WudgineHull src/main.cpp)
add_library(WudgineHullInterface INTERFACE)

#if(BUILD_EDITOR)
#    # Если опция BUILD_EDITOR включена, мы добавляем
#    # зависимость от библиотеки редактора и определяем макрос
#    target_link_libraries(WudgineHullInterface INTERFACE w:Debug w:Application w:Application.Runtime w:Application.Editor)
#    target_compile_definitions(WudgineHullInterface INTERFACE WUDGINE_EDITOR_BUILD)
#else()
#    # В противном случае, связываемся только с рантаймом
#    target_link_libraries(WudgineHullInterface INTERFACE w:Debug w:Application w:Application.Runtime)
#endif()

target_link_libraries(WudgineHullInterface INTERFACE w:Shell.Window w:Shell)


add_library(w:Hull ALIAS WudgineHullInterface)
