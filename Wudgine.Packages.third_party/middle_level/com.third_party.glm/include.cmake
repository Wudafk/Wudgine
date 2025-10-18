set(DEPENDENCY_INSTALL_FOLDER_NAME "install")

add_library(glmInterface INTERFACE)
target_include_directories(glmInterface INTERFACE
        "${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.glm.${DEPENDENCY_INSTALL_FOLDER_NAME}@1.0.1"
)
add_library(tp::glm ALIAS glmInterface)
