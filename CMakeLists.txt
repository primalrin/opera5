cmake_minimum_required(VERSION 3.15)
project(opera5_slist_pmr LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(src)
enable_testing()
add_subdirectory(tests)
