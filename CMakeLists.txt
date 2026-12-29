cmake_minimum_required(VERSION 3.16)
project(mcu_starter C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(NOT MSVC)
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(ring_buffer STATIC src/ring_buffer.c)
target_include_directories(ring_buffer PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_executable(demo src/main.c)
target_link_libraries(demo PRIVATE ring_buffer)

enable_testing()

add_executable(test_ring_buffer tests/test_ring_buffer.c)
target_link_libraries(test_ring_buffer PRIVATE ring_buffer)
add_test(NAME ring_buffer COMMAND test_ring_buffer)
