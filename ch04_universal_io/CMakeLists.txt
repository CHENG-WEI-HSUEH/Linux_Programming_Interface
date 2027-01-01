cmake_minimum_required(VERSION 3.20)
project(UniversalIO LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(universal_io STATIC
  universal_io/universal_io.cpp
)

target_include_directories(universal_io PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}
)

add_executable(UniversalIO main.cpp)

target_link_libraries(UniversalIO PRIVATE
  universal_io
)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

enable_testing()

option(ENABLE_COVERAGE "Enable coverage rate" OFF)

add_executable(UniversalIO_Test tests/universal_io_test.cpp)

target_link_libraries(UniversalIO_Test PRIVATE
  universal_io
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(UniversalIO_Test)

if(ENABLE_COVERAGE)
  target_compile_options(universal_io PRIVATE --coverage -O0 -g)
  target_link_options(universal_io PRIVATE --coverage)

  target_compile_options(UniversalIO_Test PRIVATE --coverage -O0 -g)
  target_link_options(UniversalIO_Test PRIVATE --coverage)
endif()