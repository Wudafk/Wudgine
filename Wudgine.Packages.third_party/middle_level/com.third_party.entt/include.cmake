if (NOT TARGET EnTT)
set(ENTT_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/.library/.cmake/deps/com.third_party.entt.${DEPENDENCY_INSTALL_FOLDER_NAME}@3.15.0/src" CACHE PATH "Path to EnTT library src directory")
add_subdirectory("${CMAKE_SOURCE_DIR}/.library/.cmake/deps/com.third_party.entt.${DEPENDENCY_INSTALL_FOLDER_NAME}@3.15.0" ${CMAKE_CURRENT_BINARY_DIR}/entt)
#get_target_property(_entt_include EnTT::EnTT INTERFACE_INCLUDE_DIRECTORIES)
#message(STATUS "EnTT include dirs: ${_entt_include}")
#add_library(EnTT::EnTT ALIAS EnTT)

#target_include_directories(EnTT::EnTT INTERFACE "${ENTT_INCLUDE_DIR}")

add_library(tp::entt ALIAS EnTT)
endif()