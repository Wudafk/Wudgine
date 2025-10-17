# Указываем, что это файл для кросс-компиляции
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86_64)

# Указываем путь к кросс-компилятору MinGW
# PATH_TO_MINGW должен быть заменен на реальный путь
set(TOOLCHAIN_PREFIX x86_64-w64-mingw32)
set(PATH_TO_MINGW /usr/local/opt/mingw-w64/bin) # Путь Homebrew

# Указываем C и C++ компиляторы
set(CMAKE_C_COMPILER   "${PATH_TO_MINGW}/${TOOLCHAIN_PREFIX}-gcc")
set(CMAKE_CXX_COMPILER "${PATH_TO_MINGW}/${TOOLCHAIN_PREFIX}-g++")

# Определяем местонахождение инструментов
set(CMAKE_RC_COMPILER  "${PATH_TO_MINGW}/${TOOLCHAIN_PREFIX}-windres")
set(CMAKE_FIND_ROOT_PATH "/usr/local/opt/mingw-w64") # Sysroot для поиска библиотек

# Не выполнять проверку на запуск
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
# Выполнять поиск только в Sysroot и в путях, указанных в коде
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)