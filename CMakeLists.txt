cmake_minimum_required(VERSION 3.20)
project(lab04 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang|AppleClang)$")
    message(FATAL_ERROR "Use GCC or Clang with AddressSanitizer support")
endif()

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build configuration" FORCE)
endif()

add_compile_options(-Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -fno-omit-frame-pointer)
add_link_options(-fsanitize=address,undefined)

find_package(GTest QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.15.2
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(googletest)
endif()

add_library(lab04_lib src/component.cpp src/components.cpp src/component_collection.cpp)
target_include_directories(lab04_lib PUBLIC include)

add_executable(lab04_main src/main.cpp)
target_link_libraries(lab04_main PRIVATE lab04_lib)

add_executable(tests test/components_test.cpp test/component_collection_test.cpp)
target_link_libraries(tests PRIVATE lab04_lib GTest::gtest_main)

enable_testing()
include(GoogleTest)

if(APPLE)
    set(detect_leaks 0)
else()
    set(detect_leaks 1)
endif()
gtest_discover_tests(
    tests
    DISCOVERY_MODE PRE_TEST
    PROPERTIES ENVIRONMENT "ASAN_OPTIONS=detect_leaks=${detect_leaks}:halt_on_error=1;UBSAN_OPTIONS=halt_on_error=1"
)
