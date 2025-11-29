cmake_minimum_required(VERSION 3.12)

file(GLOB MYMODULE_SRCS *.cpp)
add_library(mymodule ${MYMODULE_SRCS})
target_include_directories(mymodule PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
find_package(sockpp REQUIRED)
target_link_libraries(mymodule Sockpp::sockpp)