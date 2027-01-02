cmake_minimum_required(VERSION 3.28) # Needed to reduce version for compatibility with MS VS 2022

project(prime-headers C)

add_library(prime_headers INTERFACE)

target_include_directories(prime_headers INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/util>
)

target_compile_features(prime_headers INTERFACE c_std_11)

enable_testing()
include(CTest)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options("$<$<CONFIG:Debug>:-g3>")
    set(MEMORYCHECK_COMMAND_OPTIONS
        "--leak-check=full --show-leak-kinds=all --track-origins=yes"
        CACHE STRING "Valgrind options")
endif()

add_subdirectory(tests/data_structures/vector)
add_subdirectory(tests/data_structures/stack)
add_subdirectory(tests/data_structures/queue)
add_subdirectory(tests/data_structures/linked_list)
