cmake_minimum_required(VERSION 3.20)
project(bakery_server CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(app
    src/main.cpp
    src/bakery_item.cpp
    src/bread_item.cpp
    src/pastry_item.cpp
    src/drink_item.cpp
 "include/bakery/order_ownership.h" "include/bakery/repository.h" "include/bakery/bread_item_ops.h")

target_include_directories(app PRIVATE include)

if(MSVC)
    target_compile_options(app PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(app PRIVATE -Wall -Wextra -Wpedantic)
endif()