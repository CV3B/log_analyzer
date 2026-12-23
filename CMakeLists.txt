cmake_minimum_required(VERSION 3.20)

project(log_analyzer LANGUAGES CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(lib_tools parser.cpp reader.cpp statistics.cpp sequentialAnalyzer.cpp presentation.cpp grouping.cpp parallelAnalyzer.cpp)
add_executable(log_analyzer main.cpp)
add_executable(benchmark benchmark/benchmark.cpp)

target_link_libraries(log_analyzer PRIVATE lib_tools)
target_link_libraries(benchmark PRIVATE lib_tools)

find_package(Threads REQUIRED)
target_link_libraries(lib_tools PUBLIC Threads::Threads)

set(WARNINGS -Wall -Wextra -Wpedantic)
target_compile_options(log_analyzer PRIVATE ${WARNINGS})
target_compile_options(lib_tools PRIVATE ${WARNINGS})
target_compile_options(benchmark PRIVATE ${WARNINGS})


include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)


enable_testing()
add_executable(parser_tests tests/test_parse_measurement_valid.cpp tests/test_parse_measurement_format.cpp tests/test_parse_measurement_range.cpp)
target_link_libraries(parser_tests PRIVATE lib_tools GTest::gtest_main)

add_executable(reader_tests tests/test_read_measurements.cpp)
target_link_libraries(reader_tests PRIVATE lib_tools GTest::gtest_main)
target_compile_definitions(reader_tests PRIVATE TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests/data")

add_executable(statistics_tests tests/test_statistics.cpp)
target_link_libraries(statistics_tests PRIVATE lib_tools GTest::gtest_main)

add_executable(sequential_analyzer_tests tests/test_sequential_analyzer_analyze.cpp)
target_link_libraries(sequential_analyzer_tests PRIVATE lib_tools GTest::gtest_main)

add_executable(parallel_analyzer_tests tests/test_parallel_analyzer.cpp)
target_link_libraries(parallel_analyzer_tests PRIVATE lib_tools GTest::gtest_main)

add_executable(format_results_tests tests/test_format_results.cpp)
target_link_libraries(format_results_tests PRIVATE lib_tools GTest::gtest_main)

add_executable(algorithms_tests tests/test_algorithms.cpp)
target_link_libraries(algorithms_tests PRIVATE lib_tools GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(parser_tests)
gtest_discover_tests(reader_tests)
gtest_discover_tests(statistics_tests)
gtest_discover_tests(sequential_analyzer_tests)
gtest_discover_tests(format_results_tests)
gtest_discover_tests(parallel_analyzer_tests)
gtest_discover_tests(algorithms_tests)
