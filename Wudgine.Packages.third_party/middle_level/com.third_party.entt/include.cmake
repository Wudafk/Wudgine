set(DEPENDENCY_INSTALL_FOLDER_NAME "install")

if (NOT TARGET tp::entt)
    # 1. Определяем путь к заголовочным файлам (обратите внимание на /src)
    # Используйте абсолютный путь для корректного отображения в свойствах цели
    set(ENTT_INSTALL_DIR "${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.entt.${DEPENDENCY_INSTALL_FOLDER_NAME}@3.15.0")
    set(ENTT_INCLUDE_DIR "${ENTT_INSTALL_DIR}/src")

    # 2. Создаем библиотеку типа INTERFACE (Только заголовки, компиляция не нужна)
    # Используем 'EnTT_Library' как логическое имя цели для конфигурации
    add_library(EnTT_Library INTERFACE)

    # 3. Указываем путь к заголовочным файлам, который будет виден потребителям (INTERFACE)
    target_include_directories(EnTT_Library
            INTERFACE
            "${ENTT_INCLUDE_DIR}"
    )

    # 4. Создаем алиас (псевдоним) для удобства использования в проекте
    # Это ваша желаемая цель 'tp::entt'
    add_library(tp::entt ALIAS EnTT_Library)

    # (Опционально) Устанавливаем свойства для корректного поиска
    set_target_properties(tp::entt PROPERTIES
            INTERFACE_LINK_LIBRARIES ""
    )
endif()

# Ваш основной проект или другая библиотека, которая использует EnTT:
# target_link_libraries(MyExecutable PRIVATE tp::entt)