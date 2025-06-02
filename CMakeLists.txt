cmake_minimum_required(VERSION 3.13)

set(PROJECT pool_simulation)
project(${PROJECT})
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS true)

# Source files
set(COMMON_SOURCES
    src/attraction.cpp
    src/employee.cpp
    src/time.cpp
    src/time_of_day.cpp
    src/cashier.cpp
    src/jaccuzi.cpp
    src/lifeguard.cpp
    src/instructor.cpp
    src/sauna.cpp
    src/random.cpp
    src/slide.cpp
    src/track.cpp
    src/client.cpp
    src/enums.cpp
    src/receipt.cpp
    src/config.cpp
    src/pool.cpp
    src/pool_statistics.cpp
    src/simulation.cpp
)

set(TEST_SOURCES
    tests/main.cpp
    tests/attraction.cpp
    tests/employee.cpp
    tests/lifeguard.cpp
    tests/instructor.cpp
    tests/cashier.cpp
    tests/time.cpp
    tests/client.cpp
    tests/config.cpp
    tests/receipt.cpp
    tests/time_of_day.cpp
    tests/pool.cpp
    tests/pool_statistics.cpp
)

set(MAIN_SOURCES
    src/main.cpp
)

# Test executable
add_executable(${PROJECT}_tests ${COMMON_SOURCES} ${TEST_SOURCES})
target_compile_options(${PROJECT}_tests PRIVATE -Wall -Wextra -Wpedantic -Werror -g -O0)
target_link_libraries(${PROJECT}_tests Catch2)
target_link_options(${PROJECT}_tests PRIVATE -fsanitize=address)
target_compile_options(${PROJECT}_tests PRIVATE -fsanitize=address)
target_include_directories(${PROJECT}_tests PRIVATE lib)

# Main executable
add_executable(${PROJECT} ${COMMON_SOURCES} ${MAIN_SOURCES})
target_compile_options(${PROJECT} PRIVATE -Wall -Wextra -Wpedantic -Werror -g -O0)
target_link_options(${PROJECT} PRIVATE -fsanitize=address)
target_compile_options(${PROJECT} PRIVATE -fsanitize=address)
target_include_directories(${PROJECT} PRIVATE lib)
