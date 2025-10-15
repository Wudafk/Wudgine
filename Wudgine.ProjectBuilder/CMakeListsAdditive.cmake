

add_subdirectory(modules)
add_subdirectory(src)

#UseExecutable(HeadlessServer default)
#UseExecutable(HeadlessClient default)
#UseLibrary(WudgineBuilderGodotEditor Godot SHARED)
#UseLibrary(WudgineGodot Godot SHARED)
#UseExecutable(Jobs_Tests default)
#UseExecutable(Debug_Tests default)

#message(STATUS "Jobs_Tests = ${TARGETS}")