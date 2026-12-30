cmake_minimum_required(VERSION 3.20)
project(MPMC LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find linux threads packages
find_package(Threads REQUIRED)

add_executable(MPMC main.cpp)

# Link the libraries
target_link_libraries(MPMC PRIVATE
	Threads::Threads)

# Load CMake FetchContent packages to download GoogleTest
include(FetchContent)

# Download GoogleTest
FetchContent_Declare(
googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

# Extract & Install GoogleTest
FetchContent_MakeAvailable(googletest)

# Generate Test Cmake
enable_testing()

# Boolean on/off switch for coverage rate 
option(ENABLE_COVERAGE "Enable code coverage reporting" OFF)


# Build test execute file
add_executable(ThreadQ_test tests/ThreadQ_test.cpp)

# Include the path to test.cpp - tests/ThreadQ_test.cpp -> #include "ThreadQ/ThreadQ.hpp"
target_include_directories(ThreadQ_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Link the function libraries to Google kernel libs to GoogleTest main
target_link_libraries(ThreadQ_test PRIVATE GTest::gtest_main Threads::Threads)

# Register GoogleTest to CTest
include(GoogleTest)

# Automatically detects individual GoogleTest test cases
gtest_discover_tests(ThreadQ_test)

# Print Coverage Rate
if(ENABLE_COVERAGE)
  target_compile_options(ThreadQ_test PRIVATE --coverage -O0 -g)
  target_link_options(ThreadQ_test PRIVATE --coverage)
endif()