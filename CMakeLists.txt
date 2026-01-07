cmake_minimum_required(VERSION 3.10)

# Project Name and Version
project(MicroMatch VERSION 1.0 LANGUAGES CXX)

# Standard C++17 (Required for modern HFT features)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Default to Release mode (Optimized) if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Compiler Flags:
# -O3: Max optimization (Critical for latency)
# -Wall -Wextra: Show all warnings (Clean code practice)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")
set(CMAKE_CXX_FLAGS_RELEASE "-O3")

# Tell CMake where to look for header files (.h)
include_directories(include)

# Define source files
set(SOURCES
    src/main.cpp
    src/OrderBook.cpp
)

# --- The Interactive Engine ---
# This builds the 'market_engine' executable (Standard Mode)
add_executable(market_engine ${SOURCES})

# --- The Benchmark Tool ---
# This builds the 'market_benchmark' executable (Silent Mode)
# It defines the 'BENCHMARK_MODE' macro, which hides std::cout prints
add_executable(market_benchmark ${SOURCES})
target_compile_definitions(market_benchmark PRIVATE BENCHMARK_MODE)