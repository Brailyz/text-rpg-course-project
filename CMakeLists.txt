cmake_minimum_required(VERSION 3.20)
project(TextRPG LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(text_rpg main.cpp Game.cpp Battle.cpp World.cpp Characters.cpp Items.cpp)

if(MSVC)
    target_compile_options(text_rpg PRIVATE /utf-8 /W4)
else()
    target_compile_options(text_rpg PRIVATE -Wall -Wextra)
endif()
