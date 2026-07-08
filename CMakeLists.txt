cmake_minimum_required(VERSION 3.20)

project(SudokuGame)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

add_executable(SudokuGame
    src/main.cpp
    src/Board.cpp
    src/Button.cpp
    src/Solver.cpp
)

target_link_libraries(SudokuGame PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)