Library(StateMachine default
        SOURCES
        src/**/*.cpp
        PUBLIC_INCLUDE_DIRS
        ./include
        PRIVATE_LINK_LIBS
        PUBLIC_LINK_LIBS
)

#Library(StateMachine Godot
#        SOURCES
#        src/**/*.cpp
#        PUBLIC_INCLUDE_DIRS
#        ./include
#        PRIVATE_LINK_LIBS
#        PUBLIC_LINK_LIBS
#)

Executable(StateMachine_Tests default
        SOURCES
        tests/Tests.cpp
        PRIVATE_INCLUDE_DIRS
        PUBLIC_INCLUDE_DIRS
        PRIVATE_LINK_LIBS StateMachine:SHARED
        PUBLIC_LINK_LIBS
)

    