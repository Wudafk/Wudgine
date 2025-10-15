# Создаем интерфейсный таргет для Metal
# Он будет использоваться только на платформе macOS.
if(APPLE)
    add_library(MetalInterface INTERFACE)

    # Добавляем флаги для компоновщика, которые указывают на фреймворки
    target_link_libraries(MetalInterface INTERFACE
            "-framework Metal"
            "-framework QuartzCore"
    )

    add_library(tp::Metal ALIAS MetalInterface)
endif()