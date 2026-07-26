cmake_minimum_required(VERSION 3.15)
project(c-algorithm-exercises LANGUAGES C)

option(ALGORITHMS_ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_executable(eight_queens "八皇后/八皇后问题.c")
add_executable(knapsack "背包/背包问题.c")
add_executable(huffman "哈夫曼/哈夫曼编码.c")
add_executable(skiing "滑雪场/滑雪场问题.c")
add_executable(wooden_sticks "木棒加工/木棒加工问题.c")

set(ALGORITHM_TARGETS eight_queens knapsack huffman skiing wooden_sticks)
foreach(target IN LISTS ALGORITHM_TARGETS)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
    else()
        target_compile_options(
            ${target} PRIVATE
            -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wformat=2
        )
        if(ALGORITHMS_ENABLE_SANITIZERS)
            target_compile_options(
                ${target} PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer
            )
            target_link_options(${target} PRIVATE -fsanitize=address,undefined)
        endif()
    endif()
endforeach()

include(CTest)
if(BUILD_TESTING AND UNIX)
    add_test(
        NAME algorithm-smoke-tests
        COMMAND
            bash "${CMAKE_CURRENT_SOURCE_DIR}/tests/run_tests.sh"
            "$<TARGET_FILE:eight_queens>"
            "$<TARGET_FILE:knapsack>"
            "$<TARGET_FILE:huffman>"
            "$<TARGET_FILE:skiing>"
            "$<TARGET_FILE:wooden_sticks>"
            "${CMAKE_CURRENT_SOURCE_DIR}"
    )
endif()
