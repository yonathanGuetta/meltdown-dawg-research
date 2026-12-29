cmake_minimum_required(VERSION 3.16)

project(MeltdownDawgResearch
        VERSION 0.1.0
        LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(cache_core
    simulator/src/Cache.cpp
)

target_include_directories(cache_core PUBLIC
    simulator/include
)

target_compile_options(cache_core PRIVATE
    -Wall -Wextra -Wpedantic
)

add_executable(cache_simulator
    simulator/src/main.cpp
)

target_link_libraries(cache_simulator PRIVATE
    cache_core
)

add_executable(cache_tests
    tests/cache_tests.cpp
)

target_link_libraries(cache_tests PRIVATE
    cache_core
)

enable_testing()

add_test(NAME baseline_cache_tests
         COMMAND cache_tests)
