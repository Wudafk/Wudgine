# cmake/Modules/FindJoltPhysics.cmake

# Этот модуль позволяет CMake найти библиотеку JoltPhysics.
# Он ищет JoltConfig.cmake, который генерируется после сборки JoltPhysics.

# Поиск JoltConfig.cmake в директории, указанной JoltPhysics_DIR,
# а также в стандартных префиксах установки CMake.
message(STATUS "JOLTPHYSICS_FOUND = ${JOLTPHYSICS_FOUND}")

find_path(JOLTPHYSICS_CONFIG_DIR
    NAMES JoltConfig.cmake
    HINTS ${JoltPhysics_DIR} ${CMAKE_PREFIX_PATH}
    PATH_SUFFIXES lib/cmake/Jolt lib/cmake/JoltPhysics
    DOC "The directory containing JoltConfig.cmake for JoltPhysics"
)

# Если JoltConfig.cmake найден, включите его.
# JoltConfig.cmake сам должен определить необходимые переменные и цели (targets),
# такие как Jolt::Jolt.
if(JOLTPHYSICS_CONFIG_DIR AND EXISTS "${JOLTPHYSICS_CONFIG_DIR}/JoltConfig.cmake")
    include("${JOLTPHYSICS_CONFIG_DIR}/JoltConfig.cmake")
    set(JOLTPHYSICS_FOUND TRUE)
else()
    set(JOLTPHYSICS_FOUND FALSE)
endif()

# Обработка стандартных аргументов find_package (REQUIRED, QUIET, etc.)
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(JoltPhysics DEFAULT_MSG
    JOLTPHYSICS_CONFIG_DIR
)

message(STATUS "JOLTPHYSICS_CONFIG_DIR = ${JOLTPHYSICS_CONFIG_DIR}")

#add_library(JoltPhysics2 ALIAS Jolt::Jolt)
#add_library(tp::Jolt ALIAS Jolt::Jolt)
# Если JoltPhysics найден, мы знаем, что JoltConfig.cmake создал цель 'Jolt::Jolt'.
# Используем эту цель для линковки.
# Проверяем, существует ли базовая цель до создания алиаса
if(JOLTPHYSICS_FOUND)
    # Используем GLOBAL для установки переменной в глобальной области видимости
    if (NOT TARGET tp::JoltPhysics)
    add_library(tp::JoltPhysics ALIAS Jolt::Jolt)
    endif()
#    if (NOT TARGET tp::JoltPhysics)
#    add_library(tp::JoltPhysics ALIAS Jolt::Jolt)
#    endif ()
#    set_property(GLOBAL PROPERTY tp::JoltPhysics "Jolt::Jolt")
#    message(STATUS "tp::JoltPhysics variable set to Jolt::Jolt")
#    get_property(libName GLOBAL PROPERTY "tp::JoltPhysics")
#    message(STATUS "1 CHECK QWE = ${libName}")
#    message(STATUS "1 CHECK QWE = ${${libName}}")
#    if (DEFINED ${libName})
#        list(APPEND res_libs "${${libName}}")
#    else ()
#        list(APPEND res_libs "${libName}")
#
#    endif ()
#else()
    # Если Jolt не найден, очищаем переменную
#    set(tp::JoltPhysics "" GLOBAL)
endif()


mark_as_advanced(JOLTPHYSICS_CONFIG_DIR)