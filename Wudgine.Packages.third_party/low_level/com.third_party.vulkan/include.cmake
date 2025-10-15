add_library(VulkanInterface INTERFACE)

set(Vulkan_INCLUDE_DIRS "${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.vulkan.source/macOS/include")
set(Vulkan_LIBRARIES "${THIRD_PARTY_DEPS_SOURCES_DIR}/com.third_party.vulkan.source/macOS/lib")

# Добавляем путь к заголовочным файлам Vulkan.
# Предполагается, что Vulkan SDK установлен и переменная Vulkan_INCLUDE_DIRS
# была найдена с помощью find_package(Vulkan).
target_include_directories(VulkanInterface INTERFACE
        ${Vulkan_INCLUDE_DIRS}
)

# Добавляем библиотеки, с которыми нужно слинковаться.
# В Windows это vulkan-1.lib, в Linux - libvulkan.so, в macOS - libvulkan.dylib.
target_link_libraries(VulkanInterface INTERFACE
#        ${Vulkan_LIBRARIES}
        ${Vulkan_LIBRARIES}/libvulkan.dylib
)

add_library(tp::Vulkan ALIAS VulkanInterface)
