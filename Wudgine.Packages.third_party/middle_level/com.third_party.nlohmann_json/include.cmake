set(NLOHMANN_JSON_INSTALL_PATH "${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.nlohmann_json.${DEPENDENCY_INSTALL_FOLDER_NAME}@3.12.0")
set(NLOHMANN_JSON_INCLUDE_DIR "${NLOHMANN_JSON_INSTALL_PATH}/include") # Путь к папке с nlohmann/json.hpp

if(NOT IS_DIRECTORY "${NLOHMANN_JSON_INSTALL_PATH}")
    message(FATAL_ERROR "Nlohmann-json source directory not found at ${NLOHMANN_JSON_INSTALL_PATH}.")
else()
    message(FATAL_ERROR "2 Nlohmann-json source directory not found at ${NLOHMANN_JSON_INSTALL_PATH}.")
endif()

if (NOT TARGET tp::nlohmann_json)
    # 1. Создаем интерфейсную библиотеку (компиляция не требуется)
    add_library(NlohmannJsonInterface INTERFACE)

    # 2. Указываем, где искать заголовочные файлы
    target_include_directories(NlohmannJsonInterface
            INTERFACE
            "${NLOHMANN_JSON_INCLUDE_DIR}"
    )

    # 3. Создаем алиас для удобства (tp::nlohmann_json)
    add_library(tp::nlohmann_json ALIAS NlohmannJsonInterface)
endif()