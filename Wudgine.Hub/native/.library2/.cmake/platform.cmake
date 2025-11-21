


# --- Определение платформы ---
if (WIN32)
    message(STATUS "Platform: Windows")
    set(platformName "windows")
elseif (APPLE)
    message(STATUS "Platform: macOS / Apple")
    set(platformName "macos")
elseif (LINUX)
    message(STATUS "Platform: Linux")
    set(platformName "linux")
elseif (EMSCRIPTEN)
    message(STATUS "Platform: WebAssembly (Emscripten)")
    set(platformName "web")
elseif (UNIX)
    message(STATUS "Platform: Other UNIX")
    set(platformName "unix")
endif()
