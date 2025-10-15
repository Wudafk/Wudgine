add_library(glmInterface INTERFACE)
target_include_directories(glmInterface INTERFACE
        "${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.glm.source"
)
add_library(tp::glm ALIAS glmInterface)
