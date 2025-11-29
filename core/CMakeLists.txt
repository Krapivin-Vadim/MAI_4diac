cmake_minimum_required(VERSION 3.16)
set(CMAKE_BUILD_TYPE Debug)
project(MyProject)

add_subdirectory(tcp_client)

add_executable(my_app test_in.cpp)

# Линкуем нашу библиотеку
target_link_libraries(my_app PUBLIC mymodule)
