## Устанавливаем путь к исходникам tinygltf
#set(TINYGLTF_SUBMODULE_PATH "${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.tinygltf.${DEPENDENCY_INSTALL_FOLDER_NAME}@2.9.6")
#
## Проверяем, существует ли папка с tinygltf
#if(NOT EXISTS "${TINYGLTF_SUBMODULE_PATH}/CMakeLists.txt")
#    message(FATAL_ERROR "tinygltf submodule not found at ${TINYGLTF_SUBMODULE_PATH}. Please ensure it is added correctly and your build script is run.")
#endif()
#
#message(STATUS)
#add_subdirectory(${TINYGLTF_SUBMODULE_PATH} ${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.tinygltf.source)
#
#add_library(tp::tinygltf ALIAS tinygltf)

# Устанавливаем путь к исходникам tinygltf
set(TINYGLTF_SUBMODULE_PATH "${CMAKE_SOURCE_DIR}/.library/.cmake/deps/com.third_party.tinygltf.${DEPENDENCY_INSTALL_FOLDER_NAME}@2.9.6")
# Проверяем, существует ли папка с tinygltf
if(NOT EXISTS "${TINYGLTF_SUBMODULE_PATH}/CMakeLists.txt")
    message(FATAL_ERROR "tinygltf submodule not found at ${TINYGLTF_SUBMODULE_PATH}. Please ensure it is added correctly and your build script is run.")
endif()

message(STATUS)
add_subdirectory(${TINYGLTF_SUBMODULE_PATH} ${CMAKE_CURRENT_BINARY_DIR}/tinygltf)

add_library(tp::tinygltf ALIAS tinygltf)
