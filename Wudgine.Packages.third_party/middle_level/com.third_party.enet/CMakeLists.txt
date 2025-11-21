
set(DEPENDENCY_INSTALL_FOLDER_NAME "install")
# CMake module to find and build the ENet library from source.
# This approach is cross-platform as it relies on ENet's own CMakeLists.txt
# to handle the build process for the current platform (Windows, macOS, Linux, etc).

# --- Add ENet project from subdirectory ---

# Define the path to the ENet source code, downloaded by the script.
# Assumes THIRD_PARTY_DEPS_SOURCES_DIR is set in your main CMakeLists.txt
set(ENET_SOURCE_DIR "${CMAKE_SOURCE_DIR}/.library/.cmake/deps/com.third_party.enet.${DEPENDENCY_INSTALL_FOLDER_NAME}@1.3.18")

# Check if the source directory exists.
if(EXISTS "${ENET_SOURCE_DIR}/CMakeLists.txt")
    # Add the ENet project as a subdirectory. This command will configure and
    # create build targets for ENet (e.g., a static library named 'enet').
    # The 'EXCLUDE_FROM_ALL' option prevents ENet targets from being built
    # by default when you build your main project, unless they are linked.
    add_subdirectory(${ENET_SOURCE_DIR} ${CMAKE_CURRENT_BINARY_DIR}/enet EXCLUDE_FROM_ALL)

    # --- Create an Interface Library for easy consumption ---

    # An INTERFACE library is a modern CMake way to manage usage requirements
    # (like include directories and linked libraries) for dependencies.
    add_library(EnetInterface INTERFACE)

    # Link the 'enet' target (created by add_subdirectory) to our interface.
    # This automatically propagates ENet's include directories and library linkage
    # to any target that links against EnetInterface.
    target_link_libraries(EnetInterface INTERFACE enet)

    #
    target_include_directories(enet PUBLIC
            "${enet_SOURCE_DIR}/include"
    )

    # Create a modern alias for easier usage in your project.
    # You can now use `tp::enet` in your target_link_libraries commands.
    add_library(tp::enet ALIAS EnetInterface)

    message(STATUS "ENet library configured successfully from source.")
else()
    message(FATAL_ERROR "ENet source directory not found at ${ENET_SOURCE_DIR}. Please run the download script.")
endif()
