# Указываем путь к корню CEF.
set(CEF_ROOT "${CMAKE_SOURCE_DIR}/.wudgine/.third_party/cef")

# Добавляем путь к модулям CEF, которые содержат FindCEF.cmake
set(CMAKE_MODULE_PATH "${CEF_ROOT}/cmake" ${CMAKE_MODULE_PATH})

# FindCEF.cmake найдет все зависимости и создаст цели.
# В частности, он создаст цель `libcef_dll_wrapper`.
find_package(CEF REQUIRED)

# Создаем интерфейсную библиотеку, которая будет содержать все зависимости.
add_library(WudgineCef INTERFACE)

# Добавляем пути к заголовочным файлам.
target_include_directories(WudgineCef INTERFACE
        ${CEF_INCLUDE_PATH}
)

# Добавляем все необходимые библиотеки для линковки.
# Важно:
# 1. Мы линкуем с целевой библиотекой `libcef_dll_wrapper`, которую нашел find_package.
# 2. Мы явно указываем фреймворк, в котором находятся все недостающие символы.
#    Именно этого не хватало в ваших предыдущих попытках.
# 3. Мы также добавляем стандартные системные библиотеки.

target_link_libraries(WudgineCef INTERFACE
        libcef_dll_wrapper # Эта цель была создана find_package()
        ${CEF_STANDARD_LIBS}
#        ${CEF_LIB_DEBUG}
        ${CEF_LIB_RELEASE}
)

# Создаем алиас для удобного использования.
add_library(tp::cef ALIAS WudgineCef)