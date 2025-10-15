# Устанавливаем свойства для этой библиотеки
set_target_properties(Wudgine.Hull PROPERTIES
        # Указываем, что RPATH должен быть установлен в бинарном файле
        BUILD_WITH_INSTALL_RPATH ON
        # Говорим, что RPATH должен быть '@loader_path'
        # Это означает, что MyLibrary будет искать свои зависимости
        # в той же директории, где находится она сама.
        INSTALL_RPATH "@loader_path;@loader_path/../../../../lib;@loader_path/lib;/usr/local/lib"
)
