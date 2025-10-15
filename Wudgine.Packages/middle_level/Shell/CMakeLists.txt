set(LibraryName "Wudgine.Shell")
set(LibraryAliasName "w:Shell")

file(GLOB_RECURSE SOURCE_FILES "src/**/*.cpp")
add_library(${LibraryName} SHARED ${SOURCE_FILES})
target_include_directories(${LibraryName} PUBLIC ./include)
#if (${BUILD_EDITOR})
#    target_link_libraries(${LibraryName} PUBLIC w:Shell.Window w:Editor)
#    target_compile_definitions(${LibraryName} PUBLIC BUILD_EDITOR=1 BUILD_RUNTIME=0)
#else()
    target_link_libraries(${LibraryName} PUBLIC w:Window w:Runtime w:Render.Vulkan w:RenderGraph.Vulkan)
    target_compile_definitions(${LibraryName} PUBLIC BUILD_EDITOR=0 BUILD_RUNTIME=1)
#endif ()
target_compile_options(${LibraryName} PUBLIC -Wno-error)

add_library("${LibraryAliasName}" ALIAS ${LibraryName})

# ===========

if (APPLE)
    set(CURRENT_BUILD_LIB_PATH "${CMAKE_SOURCE_DIR}/.build/${CMAKE_BUILD_TYPE}/lib")
    # set(CURRENT_BUILD_LIB_PATH "${CMAKE_SOURCE_DIR}/.build/${CMAKE_BUILD_TYPE}/bin/Wudgine.Hull.app/Contents/lib")
endif()

set_target_properties(${LibraryName} PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY "${CURRENT_BUILD_LIB_PATH}"
        ARCHIVE_OUTPUT_DIRECTORY "${CURRENT_BUILD_LIB_PATH}"
)
message(STATUS "CURRENT_BUILD_LIB_PATH = ${CURRENT_BUILD_LIB_PATH}")
#install(TARGETS ${LibraryName}
#        DESTINATION ${CURRENT_BUILD_LIBRARIES_PATH})

# ===========


#WUDGINE_EDITOR_BUILD