cmake_minimum_required(VERSION 3.16)

project(luajit_embed_example LANGUAGES C CXX)

add_subdirectory(vendor/lua)

add_executable(embed_example main.cpp)

target_link_libraries(embed_example
    PRIVATE
        lua
)
