
# /корень_проекта/CMakeLists.txt

#include("${CMAKE_SOURCE_DIR}/.library/.cmake/.cmake")
add_subdirectory("${CMAKE_SOURCE_DIR}/.library/.cmake")
cmake_minimum_required(VERSION 3.20 FATAL_ERROR)
project("${ProjectName}" VERSION 1.0)

#if (EXISTS project.cmake)
#    include(project.cmake)
#endif()


# --- ПОДКЛЮЧЕНИЕ ФАЙЛА С ЛОГИКОЙ СБОРКИ ---
# Вся логика создания executable и бандла находится в этом файле.