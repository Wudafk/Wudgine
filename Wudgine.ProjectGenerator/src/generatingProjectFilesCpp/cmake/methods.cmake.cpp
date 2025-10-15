#include <map>
#include <string>

const std::map<std::string, std::string> methods_cmake = {
    {
        "projectRelativeDirPath", ".library/.cmake/methods.cmake"
    },
    {
        "content", R"raw(

set(_lib_keys
        SOURCES
        PRIVATE_INCLUDE_DIRS
        PUBLIC_INCLUDE_DIRS
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
        COMPILE_DEFINITIONS
        COMPILE_OPTIONS
        LINK_OPTIONS
        PRECOMPILE_HEADERS
        ADD_DEPENDENCIES
        ARCHIVE_OUTPUT_DIR
        LIBRARY_OUTPUT_DIR
        RUNTIME_OUTPUT_DIR
        CACHE INTERNAL "Allowed keys for RegisterLibrary"
)

# Сохраняем в глобальную переменную
set(LIB_SCHEMA_KEYS "${_lib_keys}" CACHE INTERNAL "Allowed schema for RegisterLibrary")
set(EXE_SCHEMA_KEYS "${_lib_keys}" CACHE INTERNAL "Allowed schema for RegisterExecutable")

function(disable_warnings target)
    target_compile_options(${target} PRIVATE
            #            -Wno-unused-variable
            -Wno-unused-parameter
            #            -Wno-missing-field-initializers
            -Wno-predefined-identifier-outside-function
            -Wno-unused-local-typedefs
            -Wno-unused-private-field
    )
endfunction()

macro(RequireThirdParty p_thirdPartyDependency)
endmacro()

macro(PreRegisterLibraryObjectAuto targetName p_targetRootDir p_thirdSide)
    cmake_parse_arguments(
            "LIB_OPTIONS"
            ""
            ""
            "${_lib_keys}"
            ${ARGN}
    )

    message(STATUS "2 ARGN = ${ARGN}")

    # ===
    set(SOURCE_FILES "")
    message(STATUS "LIB_OPTIONS_SOURCES = ${LIB_OPTIONS_SOURCES}")

    # Перебираем каждый путь из списка
    foreach (p_source_dir IN ITEMS ${LIB_OPTIONS_SOURCES})
        # Используем GLOB_RECURSE для каждого пути отдельно и добавляем результаты
        file(GLOB_RECURSE current_source_files "${p_source_dir}")
        list(APPEND SOURCE_FILES ${current_source_files})
    endforeach ()

    message(STATUS "SOURCE_FILES = ${SOURCE_FILES}")
    # ===

    add_library(Wudgine.${targetName}_${p_thirdSide}_OBJECT OBJECT ${SOURCE_FILES})

    ConfigureWudgineTargetBinding(${targetName} Wudgine.${targetName}_${p_thirdSide}_OBJECT OBJECT ${p_thirdSide} ${p_targetRootDir} ${ARGN})

    ConfigureWudgineTargetOutput(Wudgine.${targetName}_${p_thirdSide}_OBJECT ${p_thirdSide} ${ARGN})
endmacro()

# Поместите эту функцию в начало вашего CMakeLists.txt
macro(ConfigureWudgineTargetBinding p_libraryName targetName targetType p_thirdSide p_targetRootDir)
    cmake_parse_arguments(
            "OPTIONS"
            ""
            ""
            "${_lib_keys}"
            ${ARGN}
    )

    # Настройки RPATH для macOS
    if (APPLE)
        # Убеждаемся, что RPATH включается в бинарники в директории сборки
        set_property(TARGET ${targetName} PROPERTY CMAKE_SKIP_BUILD_RPATH FALSE)
        set_property(TARGET ${targetName} PROPERTY CMAKE_INSTALL_RPATH "@executable_path;@loader_path;@executable_path/../lib;@loader_path/../lib")

        set_property(TARGET ${targetName} PROPERTY INSTALL_NAME_DIR "@rpath")
        set_property(TARGET ${targetName} PROPERTY CMAKE_INSTALL_RPATH "@loader_path/../lib")
        set_property(TARGET ${targetName} PROPERTY CMAKE_BUILD_RPATH "@loader_path/../lib")

        # Для общих библиотек
        if (NOT "${targetType}" STREQUAL "EXECUTABLE")
            set_property(TARGET ${targetName} PROPERTY INSTALL_NAME_DIR "@rpath")
        endif ()
    endif ()

    set(private_dirs "${OPTIONS_PRIVATE_INCLUDE_DIRS}")
    set(public_dirs "${OPTIONS_PUBLIC_INCLUDE_DIRS}")
    set(private_libs "${OPTIONS_PRIVATE_LINK_LIBS}")
    set(public_libs "${OPTIONS_PUBLIC_LINK_LIBS}")
    set(add_deps ${OPTIONS_ADD_DEPENDENCIES})

    message(STATUS "======BEGIN ConfigureTargetBinding======")
    message(STATUS "ARGN = ${ARGN}")
    message(STATUS "targetName = ${targetName}")
    message(STATUS "private_dirs = ${private_dirs}")
    message(STATUS "public_dirs = ${public_dirs}")
    message(STATUS "private_libs = ${private_libs}")
    message(STATUS "public_libs = ${public_libs}")
    message(STATUS "compile_definitions = ${OPTIONS_COMPILE_DEFINITIONS}")
    message(STATUS "OPTIONS_COMPILE_OPTIONS = ${OPTIONS_COMPILE_OPTIONS}")
    message(STATUS "======END ConfigureTargetBinding======")


    #    file(GLOB_RECURSE SOURCE_FILES_PRIVATE_DIRS ${private_dirs})
    #    file(GLOB_RECURSE SOURCE_FILES_PUBLIC_DIRS ${public_dirs})

    # Приватные пути к заголовочным файлам
    target_include_directories(${targetName} PRIVATE
            #            "/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/Wudgine/src/WudgineCore/Debug/include"
            ${private_dirs}
    )

    # Общие пути к заголовочным файлам
    target_include_directories(${targetName} PUBLIC
            #            "/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/Wudgine/src/WudgineCore/Debug/include"
            #            "${p_targetRootDir}/include"
            ${public_dirs}
    )

    # Общие приватные и публичные зависимости
    target_link_libraries(${targetName} PRIVATE
            ${private_libs}
    )
    target_link_libraries(${targetName} PUBLIC
            #            magic_enum::magic_enum
            ${public_libs}
    )
    message(STATUS "22 private_libs = ${private_libs}")
    message(STATUS "22 public_libs = ${public_libs}")
    message(STATUS "22 private_libs targetName = ${targetName}")
    #target_link_libraries(Physics PUBLIC EnTT::EnTT)

    if (add_deps)
        add_dependencies(${targetName} ${add_deps})
    endif ()
    if (APPLE)
        target_link_options(${targetName} PRIVATE
        )
    endif ()

    #    target_link_libraries(${targetName} PUBLIC EnTT::EnTT)
    #    get_target_property(_includes ${targetName} LINK_LIBRARIES)

    message(STATUS "QQQQ: p_libraryName = ${p_libraryName}; OPTIONS_COMPILE_DEFINITIONS = ${OPTIONS_COMPILE_DEFINITIONS}")
    target_compile_definitions(${targetName} PUBLIC ${OPTIONS_COMPILE_DEFINITIONS})
    target_compile_options(${targetName} PUBLIC ${OPTIONS_COMPILE_OPTIONS})
    set_target_properties(${targetName} PROPERTIES OUTPUT_NAME ${p_libraryName})
    disable_warnings(${targetName})
endmacro()


function(ConfigureWudgineTargetOutput targetName thirdSide)
    #    set(thirdSide "default") # default
    #    if (${ARGC} GREATER 1)
    #        set(thirdSide "${ARGV1}")
    #    endif ()

    cmake_parse_arguments(
            "OPTIONS"
            ""
            ""
            "${_lib_keys}"
            ${ARGN}
    )

    if (OPTIONS_ARCHIVE_OUTPUT_DIR)
        set(ARCHIVE_OUTPUT_DIR "${OPTIONS_ARCHIVE_OUTPUT_DIR}")
    endif ()

    if (OPTIONS_LIBRARY_OUTPUT_DIR)
        set(LIBRARY_OUTPUT_DIR "${OPTIONS_LIBRARY_OUTPUT_DIR}")
    endif ()

    if (OPTIONS_RUNTIME_OUTPUT_DIR)
        set(RUNTIME_OUTPUT_DIR "${OPTIONS_RUNTIME_OUTPUT_DIR}")
    endif ()

    if (NOT RUNTIME_OUTPUT_DIR)

        message(STATUS "qq OPTIONS_RUNTIME_OUTPUT_DIR = ${OPTIONS_RUNTIME_OUTPUT_DIR}")
    endif ()

    # Устанавливаем основную директорию вывода для самой сборки
    if (${thirdSide} STREQUAL "Godot")

        if (NOT ARCHIVE_OUTPUT_DIR)
            set(ARCHIVE_OUTPUT_DIR "${PROJECT_GODOT_DEMO_ROOT_BUILD_TYPE_LIB_DIR}")
        endif ()
        if (NOT LIBRARY_OUTPUT_DIR)
            set(LIBRARY_OUTPUT_DIR "${PROJECT_GODOT_DEMO_ROOT_BUILD_TYPE_LIB_DIR}")
        endif ()
        if (NOT RUNTIME_OUTPUT_DIR)
            set(RUNTIME_OUTPUT_DIR "${PROJECT_GODOT_DEMO_ROOT_BUILD_TYPE_BIN_DIR}")
        endif ()
        #    elseif (${thirdSide} STREQUAL "UnrealEngine")
    else ()

        set(PROJECT_ROOT_BUILD_TYPE_LIB_DIR "${CURRENT_BUILD_LIB_PATH}")
        set(PROJECT_ROOT_BUILD_TYPE_BIN_DIR "${CURRENT_BUILD_BIN_PATH}")
        message(STATUS "PROJECT_ROOT_BUILD_TYPE_BIN_DIR = ${PROJECT_ROOT_BUILD_TYPE_BIN_DIR}")
        message(STATUS "PROJECT_ROOT_BUILD_TYPE_BIN_DIR = ${PROJECT_ROOT_BUILD_TYPE_BIN_DIR}")
        if (NOT ARCHIVE_OUTPUT_DIR)
            set(ARCHIVE_OUTPUT_DIR "${PROJECT_ROOT_BUILD_TYPE_LIB_DIR}")
        endif ()
        if (NOT LIBRARY_OUTPUT_DIR)
            set(LIBRARY_OUTPUT_DIR "${PROJECT_ROOT_BUILD_TYPE_LIB_DIR}")
        endif ()
        if (NOT RUNTIME_OUTPUT_DIR)
            set(RUNTIME_OUTPUT_DIR "${PROJECT_ROOT_BUILD_TYPE_BIN_DIR}")
        endif ()

    endif ()

    set(CMAKE_BINARY_DIR "${CMAKE_SOURCE_DIR}/build/${CMAKE_BUILD_TYPE}") # Предполагаем, что 'build' находится в корне проекта

    set(LIBRARY_OUTPUT_DIRECTORY_DEBUG_LIB "${CMAKE_BINARY_DIR}/lib")
    set(LIBRARY_OUTPUT_DIRECTORY_DEBUG_BIN "${CMAKE_BINARY_DIR}/bin")

    set_target_properties(${targetName} PROPERTIES
            LIBRARY_OUTPUT_DIRECTORY_DEBUG "${LIBRARY_OUTPUT_DIRECTORY_DEBUG_LIB}"
            ARCHIVE_OUTPUT_DIRECTORY_DEBUG "${LIBRARY_OUTPUT_DIRECTORY_DEBUG_LIB}"
            RUNTIME_OUTPUT_DIRECTORY_DEBUG "${LIBRARY_OUTPUT_DIRECTORY_DEBUG_BIN}"
            LIBRARY_OUTPUT_DIRECTORY_RELEASE "${LIBRARY_OUTPUT_DIRECTORY_DEBUG_LIB}"
            ARCHIVE_OUTPUT_DIRECTORY_RELEASE "${LIBRARY_OUTPUT_DIRECTORY_DEBUG_LIB}"
            RUNTIME_OUTPUT_DIRECTORY_RELEASE "${LIBRARY_OUTPUT_DIRECTORY_DEBUG_BIN}"
            LIBRARY_OUTPUT_DIRECTORY_RELWITHDEBINFO "${LIBRARY_OUTPUT_DIRECTORY_DEBUG_LIB}"
            ARCHIVE_OUTPUT_DIRECTORY_RELWITHDEBINFO "${LIBRARY_OUTPUT_DIRECTORY_DEBUG_LIB}"
            RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${LIBRARY_OUTPUT_DIRECTORY_DEBUG_BIN}"
    )

    message(STATUS "qq ARGN = ${ARGN}")
    message(STATUS "qq targetName = ${targetName}")
    message(STATUS "qq LIBRARY_OUTPUT_DIR = ${LIBRARY_OUTPUT_DIR}")
    message(STATUS "qq RUNTIME_OUTPUT_DIR = ${RUNTIME_OUTPUT_DIR}")

    #    get_target_property(TARGET_FILE_PATH ${targetName} LOCATION)

endfunction()

macro(LibraryAuto targetName p_thirdSide libraryType p_targetRootDir)
    cmake_parse_arguments(
            "LIB_OPTIONS"
            ""
            ""
            "${_lib_keys}"
            ${ARGN}
    )
    message(STATUS "1 LibraryAuto targetName = ${targetName}; ARGN = ${ARGN}")
    add_library("Wudgine.${targetName}_${p_thirdSide}_${libraryType}" ${libraryType} $<TARGET_OBJECTS:Wudgine.${targetName}_${p_thirdSide}_OBJECT>)

    ConfigureWudgineTargetBinding("Wudgine.${targetName}" "Wudgine.${targetName}_${p_thirdSide}_${libraryType}" ${libraryType} ${p_thirdSide} ${p_targetRootDir} ${ARGN})

    ConfigureWudgineTargetOutput("Wudgine.${targetName}_${p_thirdSide}_${libraryType}" ${p_thirdSide} ${ARGN})
endmacro()


macro(ExecutableAuto targetName p_thirdSide p_targetRootDir)
    #    ProcessArgs(${p_targetRootDir} ${p_thirdSide} new_ARGN ${ARGN})
    cmake_parse_arguments(
            "EXE_OPTIONS"
            ""
            ""
            "${_lib_keys}"
            ${ARGN}
    )

    # ===
    set(SOURCE_FILES "")

    # Перебираем каждый путь из списка
    foreach (p_source_dir IN ITEMS ${EXE_OPTIONS_SOURCES})
        # Используем GLOB_RECURSE для каждого пути отдельно и добавляем результаты
        file(GLOB_RECURSE current_source_files "${p_source_dir}")
        list(APPEND SOURCE_FILES ${current_source_files})
    endforeach ()

    message(STATUS "SOURCE_FILES = ${SOURCE_FILES}")
    # ===

    add_executable(${targetName} ${SOURCE_FILES})

    # ❗ Вызываем базовую функцию
    ConfigureWudgineTargetBinding(${targetName} ${targetName} EXECUTABLE ${p_thirdSide} ${p_targetRootDir} ${ARGN})

    # Настройки специфичные для исполняемого файла
    set_property(TARGET ${targetName} PROPERTY CM4AKE_SKIP_BUILD_RPATH FALSE)

    ConfigureWudgineTargetOutput(${targetName} "default" ${ARGN})
    # ... другие настройки ...
endmacro()

set(LIBRARIES_BUILD_TYPE "SHARED")

macro(Library targetName p_thirdSide)
    cmake_parse_arguments(
            "LIB_OPTIONS"
            ""
            "LIBRARY_TYPE"
            "${_lib_keys}"
            ${ARGN}
    )
    if (NOT LIB_OPTIONS_LIBRARY_TYPE)
        set(LIB_OPTIONS_LIBRARY_TYPE "${LIBRARIES_BUILD_TYPE}")
    endif ()

    message(STATUS "LIB_OPTIONS_LIBRARY_TYPE = ${LIB_OPTIONS_LIBRARY_TYPE}")
    message(STATUS "ARGN = ${ARGN}")

    if (NOT TARGET "Wudgine.${targetName}_${p_thirdSide}_OBJECT")
        PreRegisterLibraryObjectAuto(${targetName} ${CMAKE_CURRENT_SOURCE_DIR} ${p_thirdSide}
                ${ARGN}
        )
    endif ()
    message(STATUS "1 Library targetName = ${targetName}; ARGN = ${ARGN}")
    LibraryAuto(${targetName} ${p_thirdSide} ${LIB_OPTIONS_LIBRARY_TYPE} ${CMAKE_CURRENT_SOURCE_DIR} ${ARGN})

    add_library("w:${targetName}" ALIAS "Wudgine.${targetName}_default_${LIBRARIES_BUILD_TYPE}")
endmacro()



macro(Executable targetName p_thirdSide)
    ExecutableAuto(${targetName} ${p_thirdSide} ${CMAKE_CURRENT_SOURCE_DIR}
            "${ARGN}"
    )
endmacro()

)raw"
    }
};
