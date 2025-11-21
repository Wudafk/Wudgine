# Этот файл был сгенерирован автоматически менеджером пакетов Wudgine.
# НЕ РЕДАКТИРУЙТЕ ЕГО ВРУЧНУЮ!
# Он содержит команды для линковки всех необходимых библиотек.

message(STATUS "Wudgine: Linking project with managed dependencies...")
# Libraries from package: com.third_party.magic_enum
target_link_libraries(WudgineProjectPackages INTERFACE tp::magic_enum)

# Libraries from package: com.wudgine.debug
target_link_libraries(WudgineProjectPackages INTERFACE w:Debug)

