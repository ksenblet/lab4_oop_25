cmake_minimum_required(VERSION 3.10)
project(lab4)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/inline)

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.0
  TLS_VERIFY false
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(main src/main.cpp)
target_include_directories(main PRIVATE include)

enable_testing()

add_executable(allTests 
    tests/pointTest.cpp
    tests/figuresTest.cpp
    tests/arraysTest.cpp
)
target_include_directories(allTests PRIVATE include)

target_link_libraries(allTests gtest gtest_main)

include(GoogleTest)
gtest_discover_tests(allTests)