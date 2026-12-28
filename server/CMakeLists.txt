cmake_minimum_required(VERSION 3.20)
project(bakery_server CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(httplib
    GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
    GIT_TAG v0.67.0
)

FetchContent_Declare(json
    URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_MakeAvailable(httplib json)

add_executable(app
    src/main.cpp
    src/dto.cpp
    src/bakery_item.cpp
    src/bread_item.cpp
    src/pastry_item.cpp
    src/drink_item.cpp
)

target_include_directories(app PRIVATE include)

target_link_libraries(app PRIVATE
    httplib::httplib
    nlohmann_json::nlohmann_json
)

target_compile_features(app PRIVATE cxx_std_20)

if(MSVC)
    target_compile_options(app PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(app PRIVATE -Wall -Wextra -Wpedantic)
endif()