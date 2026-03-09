cmake_minimum_required(VERSION 3.10)
project(lab2_linked_order LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(linked_order_lib INTERFACE)
target_include_directories(linked_order_lib INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(tests tests/test.cpp)
if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(tests PRIVATE -fsanitize=address -fno-omit-frame-pointer -g)
    target_link_options(tests PRIVATE -fsanitize=address)
endif()
target_link_libraries(tests PRIVATE linked_order_lib)
