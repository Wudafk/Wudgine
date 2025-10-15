RequireThirdParty(tp::nlohmann_json)
RequireThirdParty(tp::stb_image)
RequireThirdParty(tp::tinygltf)

set(LibraryName "Wudgine.Asset")
set(LibraryAliasName "w:Asset")

file(GLOB_RECURSE SOURCE_FILES "src/**/*.cpp")
add_library(${LibraryName} SHARED ${SOURCE_FILES})
target_include_directories(${LibraryName} PUBLIC ./include)
target_link_libraries(${LibraryName} PUBLIC tp::nlohmann_json w:Asset.Types w:Debug w:DI tp::stb_image tp::tinygltf)
#target_compile_definitions(${LibraryName} PUBLIC GODOT_BUILD=0)
target_compile_options(${LibraryName} PUBLIC -Wno-error)

add_library("${LibraryAliasName}" ALIAS ${LibraryName})

# ===========

if (APPLE)
    set(WUDGINE_CURRENT_BUILD_LIB_PATH "${CMAKE_SOURCE_DIR}/.build/${CMAKE_BUILD_TYPE}/lib")
    # set(WUDGINE_CURRENT_BUILD_LIB_PATH "${CMAKE_SOURCE_DIR}/.build/${CMAKE_BUILD_TYPE}/bin/Wudgine.Hull.app/Contents/lib")
endif()

set_target_properties(${LibraryName} PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY "${WUDGINE_CURRENT_BUILD_LIB_PATH}"
        ARCHIVE_OUTPUT_DIRECTORY "${WUDGINE_CURRENT_BUILD_LIB_PATH}"
)
message(STATUS "WUDGINE_CURRENT_BUILD_LIB_PATH = ${WUDGINE_CURRENT_BUILD_LIB_PATH}")
#install(TARGETS ${LibraryName}
#        DESTINATION ${CURRENT_BUILD_LIBRARIES_PATH})

# ===========