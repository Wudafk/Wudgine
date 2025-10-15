# cmake/Modules/FindCapNProto.cmake

# Этот модуль находит библиотеку и исполняемый файл Cap'n Proto.
# Он устанавливает следующие переменные:
# CAPNPROTO_FOUND        - True, если Cap'n Proto найден
# CAPNPROTO_INCLUDE_DIRS - Директории с заголовочными файлами Cap'n Proto
# CAPNPROTO_LIBRARIES    - Библиотеки Cap'n Proto для линковки
# CAPNPROTO_EXECUTABLE   - Путь к исполняемому файлу 'capnp'

# 1. Поиск исполняемого файла 'capnp'
find_program(CAPNPROTO_EXECUTABLE
    NAMES capnp
    PATHS
        /usr/local/bin # Стандартный путь Homebrew для бинарников на macOS
        /opt/homebrew/bin # Для Homebrew на macOS M1/M2
        /usr/bin
        /bin
    DOC "Path to the capnp executable"
)

# 2. Поиск директории с заголовочными файлами Cap'n Proto (например, capnp/capnp.h)
find_path(CAPNPROTO_INCLUDE_DIR
    NAMES capnp/message.h # <--- Changed to message.h
    PATHS
        /opt/homebrew/Cellar/capnp/1.2.0/include # (Keep this if you added it earlier)
        /usr/local/include
        /opt/homebrew/include
        /usr/include
    DOC "The directory where Cap'n Proto headers are located (e.g., capnp/message.h)"
)

# 3. Поиск библиотек Cap'n Proto (например, libcapnp.a, libkj.a)
find_library(CAPNPROTO_CAPNP_LIBRARY
    NAMES capnp
    PATHS
        /usr/local/lib
        /opt/homebrew/lib
        /usr/lib
    DOC "The Cap'n Proto core library"
)

find_library(CAPNPROTO_KJ_LIBRARY
    NAMES kj
    PATHS
        /usr/local/lib
        /opt/homebrew/lib
        /usr/lib
    DOC "The Cap'n Proto KJ library"
)

# Объединение найденных библиотек
set(CAPNPROTO_LIBRARIES ${CAPNPROTO_CAPNP_LIBRARY} ${CAPNPROTO_KJ_LIBRARY})

# Объединение найденных заголовочных директорий
set(CAPNPROTO_INCLUDE_DIRS ${CAPNPROTO_INCLUDE_DIR})

# 4. Обработка стандартных аргументов find_package (REQUIRED, QUIET и т.д.)
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(CapNProto DEFAULT_MSG
    CAPNPROTO_EXECUTABLE
    CAPNPROTO_INCLUDE_DIR
    CAPNPROTO_CAPNP_LIBRARY
    CAPNPROTO_KJ_LIBRARY
)

# Вывод статуса для отладки
if(CAPNPROTO_FOUND)
    message(STATUS "Found Cap'n Proto: ${CAPNPROTO_EXECUTABLE}")
    message(STATUS "  Includes: ${CAPNPROTO_INCLUDE_DIRS}")
    message(STATUS "  Libraries: ${CAPNPROTO_LIBRARIES}")
else()
    message(STATUS "Cap'n Proto not found.")
endif()

mark_as_advanced(
    CAPNPROTO_EXECUTABLE
    CAPNPROTO_INCLUDE_DIR
    CAPNPROTO_CAPNP_LIBRARY
    CAPNPROTO_KJ_LIBRARY
)


if(CAPNPROTO_FOUND)
    add_library(CapNProto::CapNProto INTERFACE IMPORTED)
    set_target_properties(CapNProto::CapNProto PROPERTIES
            INTERFACE_INCLUDE_DIRECTORIES "${CAPNPROTO_INCLUDE_DIRS}"
            INTERFACE_LINK_LIBRARIES "${CAPNPROTO_LIBRARIES}"
    )

    add_library(tp::capnproto ALIAS CapNProto::CapNProto)
endif()