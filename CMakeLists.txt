cmake_minimum_required(VERSION 3.13)

set(PROJECT pool_simulation)
project(${PROJECT})
set(CMAKE_CXX_STANDARD 20)

# Source files
set(COMMON_SOURCES

)

set(TEST_SOURCES
    tests/sample_test.cpp
)

set(MAIN_SOURCES
    src/main.cpp
)

# Test executable
add_executable(${PROJECT}_tests ${COMMON_SOURCES} ${TEST_SOURCES})
target_compile_options(${PROJECT}_tests PRIVATE -Wall -Wextra -Wpedantic -Werror -g -O0)
target_link_libraries(${PROJECT}_tests Catch2)

# Main executable
add_executable(${PROJECT} ${COMMON_SOURCES} ${MAIN_SOURCES})
target_compile_options(${PROJECT} PRIVATE -Wall -Wextra -Wpedantic -Werror -g -O0)
