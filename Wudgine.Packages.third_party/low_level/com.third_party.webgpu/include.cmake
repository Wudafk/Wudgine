# WebGPU.cmake
add_library(WebGPUInterface INTERFACE)

set(WEBGPU_ROOT "${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.webgpu.source")

set(WEBGPU_INSTALL_ROOT "${WEBGPU_ROOT}/install")
set(WEBGPU_NATIVE_SRC "${WEBGPU_ROOT}/wgpu-native")

# 1. Пути к заголовочным файлам
# Мы включаем 
# a) Каталог, куда мы скачали webgpu.hpp
# б) Каталог, где wgpu-native хранит официальный C API (webgpu.h)
target_include_directories(WebGPUInterface INTERFACE
        # Для webgpu.hpp
        ${WEBGPU_ROOT}/include
        # Для webgpu.h (C API)
        ${WEBGPU_NATIVE_SRC}/ffi/webgpu-headers
        # Для dawn/native/DawnNative.h, если ты решишь использовать Dawn
        # ${DAWN_INSTALL_ROOT}/include
)

# 2. Подключение библиотек
# Мы подключаем статическую библиотеку, созданную в build-webgpu.sh
target_link_libraries(WebGPUInterface INTERFACE
        # Статическая библиотека wgpu-native
        ${WEBGPU_INSTALL_ROOT}/lib/libwgpu_native.a
        # Системные фреймворки, необходимые для wgpu-native на macOS (Metal)
        "-framework Metal"
        "-framework Foundation"
        "-framework Cocoa"
        "-framework IOKit"
)

# Платформенный хинт: WebGPU требует GLFW/SDL/иной либы для создания WGPUSurface.
# В реальном проекте, ты добавишь ее здесь.
# target_link_libraries(WebGPUInterface INTERFACE GLFW::GLFW)

add_library(tp::WebGPU ALIAS WebGPUInterface)