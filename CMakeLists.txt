cmake_minimum_required(VERSION 3.30)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(PROJECT_NAME Arithmetic-translator)
project(${PROJECT_NAME})


add_library(Arithmetic-translator-lib STATIC src/translator.cpp src/evaluator.cpp
src/lexical_analysis.cpp src/postfix_converter.cpp src/syntactic_analysis.cpp)

target_include_directories(Arithmetic-translator-lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -fsanitize=address,undefined -Wall -Wextra -Wpedantic")

target_link_options(Arithmetic-translator-lib PUBLIC -fsanitize=address,undefined)

add_executable(Arithmetic-translator src/main.cpp)
target_link_libraries(Arithmetic-translator PRIVATE Arithmetic-translator-lib)

include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.15.2
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(googletest)

enable_testing()
include(GoogleTest)

add_executable(run_tests
    tests/test_lexical_analysis.cpp
    tests/test_syntactic_analysis.cpp
    tests/test_postfix_converter.cpp
    tests/test_evaluator.cpp
    tests/test_translator.cpp
)

target_link_libraries(run_tests PRIVATE
    Arithmetic-translator-lib
    GTest::gtest_main
)

gtest_discover_tests(run_tests)