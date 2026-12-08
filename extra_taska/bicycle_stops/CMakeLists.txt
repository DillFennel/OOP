cmake_minimum_required(VERSION 3.24)
project(bicycle_stops LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.zip
)
set(BUILD_GMOCK OFF)
FetchContent_MakeAvailable(googletest)

add_executable(bicycle_stops main.cpp)
add_executable(bicycle_tests tests.cpp)
target_link_libraries(bicycle_tests PRIVATE GTest::gtest_main)

enable_testing()
include(GoogleTest)
gtest_discover_tests(bicycle_tests)
