cmake_minimum_required(VERSION 3.16)
project(ChessOOP VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Collect all implementation files except main.cpp into a reusable library
file(GLOB_RECURSE CHESS_LIB_SOURCES CONFIGURE_DEPENDS "src/*/*.cpp")

add_executable(chess src/main.cpp ${CHESS_LIB_SOURCES})
target_include_directories(chess PRIVATE include)

# Unit tests target
file(GLOB_RECURSE CHESS_TEST_SOURCES CONFIGURE_DEPENDS "tests/*.cpp")
add_executable(chess_tests ${CHESS_TEST_SOURCES} ${CHESS_LIB_SOURCES})
target_include_directories(chess_tests PRIVATE include)
