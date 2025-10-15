include(FetchContent)

FetchContent_Declare(
        magic_enum
        GIT_REPOSITORY https://github.com/Neargye/magic_enum.git
        GIT_TAG v0.9.7
)

FetchContent_MakeAvailable(magic_enum)

add_library(tp::magic_enum ALIAS magic_enum)


## Создаём свою цель-обёртку
#add_library(magic_enum_wrapper INTERFACE)
#
## Подключаем оригинальную цель
#target_link_libraries(magic_enum_wrapper INTERFACE magic_enum)
#
## Добавляем include-директории явно
#target_include_directories(magic_enum_wrapper INTERFACE
#        "${magic_enum_SOURCE_DIR}/include"
#)
#
## (опционально) создаём alias
#add_library(magic_enum::magic_enum ALIAS magic_enum_wrapper)
