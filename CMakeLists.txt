cmake_minimum_required(VERSION 3.1...4.1)
project(
    cstl
    VERSION 1.0
    LANGUAGES C)

add_library(cstl STATIC src/vector.c)
target_include_directories(cstl PUBLIC include)

add_subdirectory(test)