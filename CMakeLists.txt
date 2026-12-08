cmake_minimum_required(VERSION 3.16)
project(watermark LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(watermark_lib lib/bmp.cpp lib/watermark.cpp)
target_include_directories(watermark_lib PUBLIC lib)

add_executable(watermark src/main.cpp)
target_link_libraries(watermark PRIVATE watermark_lib)

find_package(GTest QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip)
    FetchContent_MakeAvailable(googletest)
endif()

enable_testing()
add_subdirectory(tests)