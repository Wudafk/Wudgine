# Создаем интерфейсный таргет для Metal
# Он будет использоваться только на платформе macOS.
add_library(MetalInterface INTERFACE)

if(APPLE)

    # Добавляем флаги для компоновщика, которые указывают на фреймворки
    target_link_libraries(MetalInterface INTERFACE
            "-framework Metal"
            "-framework QuartzCore"
    )

endif()
add_library(tp::Metal ALIAS MetalInterface)
