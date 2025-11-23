
add_subdirectory("${CMAKE_SOURCE_DIR}/.library/.cmake")
cmake_minimum_required(VERSION 3.20 FATAL_ERROR)
project("${ProjectName}" VERSION 1.0)



target_link_libraries(WudgineProjectPackages INTERFACE w:HubCLIAPI)
