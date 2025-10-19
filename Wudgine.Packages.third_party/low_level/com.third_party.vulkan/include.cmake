add_library(VulkanInterface INTERFACE)

set(VULKAN_VERSION "1.4.328.1")
if (NOT DEFINED DEPENDENCY_INSTALL_FOLDER_NAME)
set(DEPENDENCY_INSTALL_FOLDER_NAME "install")
endif()

# ----------------------------------------------------------------------
# УСЛОВНАЯ НАСТРОЙКА ДЛЯ WINDOWS И MACOS
# ----------------------------------------------------------------------
#set(UL_PLATFORM "windows")
#set(UL_PLATFORM "macos")
if (WIN32)
#if(UL_PLATFORM MATCHES "windows")
    set(VULKAN_INCLUDE_DIR "${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.vulkan.${DEPENDENCY_INSTALL_FOLDER_NAME}@${VULKAN_VERSION}/macOS/include")
    set(VULKAN_SDK_ROOT "${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.vulkan.${DEPENDENCY_INSTALL_FOLDER_NAME}@${VULKAN_VERSION}/windows")

    # 2. Установите подсказки для поиска Vulkan
    # FindVulkan.cmake проверит эти переменные, чтобы найти SDK
    set(VULKAN_SDK "${VULKAN_SDK_ROOT}")
    #    set(VULKAN_INCLUDE_DIR "${VULKAN_SDK_ROOT}/include")

    # Для MinGW (кросс-компиляция) нам нужна .a библиотека
    # Здесь предполагается, что вы используете 64-битную сборку
    set(VULKAN_LIBRARY_DIR "${VULKAN_SDK_ROOT}/lib") # Или .dll.a, зависит от SDK

    target_link_directories(VulkanInterface INTERFACE
            "${VULKAN_LIBRARY_DIR}"
    )
    target_link_libraries(VulkanInterface INTERFACE
            # Присоединяем полный путь к библиотеке
            vulkan-1
    )
    # В MinGW-окружении часто используется псевдоним `vulkan-1` для линковки
    # Попробуем найти пакет
    #    find_package(Vulkan REQUIRED CONFIG HINTS ${VULKAN_SDK_ROOT})
    # Используйте HINTS для указания на корневую папку SDK

elseif (APPLE)
#elseif(UL_PLATFORM MATCHES "macos")
    #    # Для macOS (Ваша исходная конфигурация)
    #    set(Vulkan_INCLUDE_DIRS "${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.vulkan.source/macOS/include")
    #    set(Vulkan_LIBRARY_FILE "libvulkan.dylib")
    #    set(Vulkan_LIBRARY_PATH "${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.vulkan.source/macOS/lib")
    #
    #
    #    target_link_libraries(VulkanInterface INTERFACE
    #            # Присоединяем полный путь к библиотеке
    #            ${Vulkan_LIBRARY_PATH}/${Vulkan_LIBRARY_FILE}
    #    )

    set(VULKAN_INCLUDE_DIRS "${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.vulkan.${DEPENDENCY_INSTALL_FOLDER_NAME}@${VULKAN_VERSION}/macOS/include")
    set(VULKAN_LIBRARIES "${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.vulkan.${DEPENDENCY_INSTALL_FOLDER_NAME}@${VULKAN_VERSION}/macOS/lib")

    # Добавляем библиотеки, с которыми нужно слинковаться.
    # В Windows это vulkan-1.lib, в Linux - libvulkan.so, в macOS - libvulkan.dylib.
    target_link_libraries(VulkanInterface INTERFACE
            #        ${Vulkan_LIBRARIES}
            ${VULKAN_LIBRARIES}/libvulkan.dylib
    )

else()
    # Обработка других платформ (например, Linux)
    # Используйте find_package(Vulkan) или настройте пути для Linux
    message(FATAL_ERROR "Vulkan configuration is missing for platform: ${UL_PLATFORM}")
endif()

# ----------------------------------------------------------------------
# Применение настроек
# ----------------------------------------------------------------------

# Добавляем путь к заголовочным файлам Vulkan.
# Предполагается, что Vulkan SDK установлен и переменная Vulkan_INCLUDE_DIRS
# была найдена с помощью find_package(Vulkan).

target_include_directories(VulkanInterface INTERFACE
        ${VULKAN_INCLUDE_DIR}
)

add_library(tp::Vulkan ALIAS VulkanInterface)