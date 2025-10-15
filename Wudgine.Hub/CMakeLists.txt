# <!=Begin Wudgine Code Generated=!>
# Warning!
# 1. Modify this file only after performing step 2.
# 2. If the compiler finds an exact match of the following line "ImportMainModule()" with exact string match, then it will not modify this root CMakeLists.txt.
cmake_minimum_required(VERSION 3.19 FATAL_ERROR)
#cmake_policy(SET CMP0140 NEW)
set(WUDGINE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.wudgine")
set(DEPS_SOURCES_DIR "${WUDGINE_ROOT}/.deps")
#set(CMAKE_CURRENT_BINARY_DIR "${CMAKE_CURRENT_SOURCE_DIR}/.wudgine/.build/.build_cmake/Debug")
set(WUDGINE_MAIN_MODULE "${WUDGINE_ROOT}/CMakeLists.txt")

set(PROJECT_NAME "MyDevProject_Test")
project(${PROJECT_NAME} LANGUAGES CXX)

macro(not_replacable_include)
    include(${ARGV})
endmacro()
macro(ImportMainModule)
    not_replacable_include(${WUDGINE_MAIN_MODULE})
endmacro()

message(STATUS "DWUDGINE_MAIN_MODULE = ${WUDGINE_MAIN_MODULE}")

ImportMainModule()
include(CMakeListsAdditive.cmake)

message(STATUS "BUILDER_BUILDING = ${BUILDER_BUILDING}")
#Library(WudgineGeneratedGodotExtension Godot
#        SOURCES
#        ./WudgineGeneratedGodotExtensionEmpty.cpp
#        PRIVATE_DIRS
#        #        ./include
#        PUBLIC_DIRS
#        PRIVATE_LIBS tp::godot_cpp Debug:STATIC
#        PUBLIC_LIBS
#        COMPILE_DEFINITIONS
#)
#UseLibrary(WudgineGeneratedGodotExtension Godot SHARED)

#UseLibrary(Debug default SHARED)
#UseLibrary(WudgineBuilderGodotEditor Godot SHARED)
#UseExecutable(WudgineBuilder default)
set(check 1)
if (check EQUAL 1)
    ActiveAllTargets()
endif ()
ProcessUseTargets()
ImportThirdPartyDependencies()
UseTargets()
RunCompile()

# <!=End Wudgine Code Generated=!>
