# Сборка для Windows (Visual Studio открывает папку с этим файлом как проект) и любой IDE.
# На Linux и macOS достаточно Makefile.
cmake_minimum_required(VERSION 3.16)
project(publication CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB SOURCES src/*.cpp)
add_executable(publication ${SOURCES})

if(MSVC)
    # Исходники в UTF-8 без BOM: без /utf-8 MSVC читает их в кодировке системы и портит кириллицу
    target_compile_options(publication PRIVATE /utf-8 /W4)
else()
    target_compile_options(publication PRIVATE -Wall -Wextra -pedantic)
endif()
