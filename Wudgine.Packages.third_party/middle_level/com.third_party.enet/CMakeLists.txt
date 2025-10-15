# Включаем FetchContent для загрузки зависимостей
include(FetchContent)

# Объявляем зависимость ENet
FetchContent_Declare(
        enet
        GIT_REPOSITORY https://github.com/lsalzman/enet.git
        GIT_TAG v1.3.18 # Используйте последнюю стабильную версию
)

# Загружаем и делаем ENet доступным
FetchContent_MakeAvailable(enet)

target_include_directories(enet PUBLIC
        "${enet_SOURCE_DIR}/include"
)

add_library(tp::enet ALIAS enet)
