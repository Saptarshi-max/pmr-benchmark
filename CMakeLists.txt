cmake_minimum_required(VERSION 3.15)
project(pmr_benchmark CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler flags for performance benchmarking
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -march=native -DNDEBUG")

# Optional: Embedded simulation flags
option(SIMULATE_EMBEDDED "Simulate embedded constraints" OFF)
if(SIMULATE_EMBEDDED)
    add_compile_definitions(SIMULATE_EMBEDDED)
endif()

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/src)

# Common utilities library
add_library(benchmark_utils INTERFACE)
target_include_directories(benchmark_utils INTERFACE 
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)

# Benchmark executables
add_executable(benchmark_vector src/benchmark_vector.cpp)
target_link_libraries(benchmark_vector benchmark_utils)

add_executable(benchmark_string src/benchmark_string.cpp)
target_link_libraries(benchmark_string benchmark_utils)

add_executable(benchmark_map src/benchmark_map.cpp)
target_link_libraries(benchmark_map benchmark_utils)

add_executable(benchmark_mixed src/benchmark_mixed.cpp)
target_link_libraries(benchmark_mixed benchmark_utils)

# Find Python for report generation (optional)
find_package(Python3 COMPONENTS Interpreter)
if(Python3_FOUND)
    message(STATUS "Python found: ${Python3_EXECUTABLE}")
    
    # Custom target to run all benchmarks and generate report
    add_custom_target(run_all
        COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_SOURCE_DIR}/results/raw
        COMMAND $<TARGET_FILE:benchmark_vector> > ${CMAKE_SOURCE_DIR}/results/raw/vector.csv
        COMMAND $<TARGET_FILE:benchmark_string> > ${CMAKE_SOURCE_DIR}/results/raw/string.csv
        COMMAND $<TARGET_FILE:benchmark_map> > ${CMAKE_SOURCE_DIR}/results/raw/map.csv
        COMMAND $<TARGET_FILE:benchmark_mixed> > ${CMAKE_SOURCE_DIR}/results/raw/mixed.csv
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/scripts/generate_report.py
        DEPENDS benchmark_vector benchmark_string benchmark_map benchmark_mixed
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMENT "Running all benchmarks and generating report..."
    )
endif()

# Installation
install(TARGETS 
    benchmark_vector 
    benchmark_string 
    benchmark_map 
    benchmark_mixed
    RUNTIME DESTINATION bin
)

# Testing support
enable_testing()
add_test(NAME vector_test COMMAND benchmark_vector --quick)
add_test(NAME string_test COMMAND benchmark_string --quick)
add_test(NAME map_test COMMAND benchmark_map --quick)
add_test(NAME mixed_test COMMAND benchmark_mixed --quick)