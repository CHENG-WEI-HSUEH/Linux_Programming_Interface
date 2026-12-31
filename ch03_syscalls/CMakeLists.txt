cmake_minimum_required(VERSION 3.20)
project(Syscalls LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(boundary_errors STATIC
  BoundaryErrors/boundary_errors.cpp
)

target_include_directories(boundary_errors PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(Syscalls main.cpp)

target_link_libraries(Syscalls PRIVATE
  boundary_errors
)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

FetchContent_MakeAvailable(googletest)

enable_testing()

option(ENABLE_COVERAGE "Enable Coverage Rate" OFF)

add_executable(BoundaryErrors_test tests/BoundaryErrors_test.cpp)

target_include_directories(BoundaryErrors_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(BoundaryErrors_test PRIVATE
  boundary_errors 
  GTest::gtest_main)

include(GoogleTest)

gtest_discover_tests(BoundaryErrors_test)

if(ENABLE_COVERAGE)
  target_compile_options(BoundaryErrors_test PRIVATE --coverage -O0 -g)
  target_link_options(BoundaryErrors_test PRIVATE --coverage)
endif()