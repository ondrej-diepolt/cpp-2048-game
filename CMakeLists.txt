cmake_minimum_required(VERSION 4.00)
project(CPP_2048)

set(CMAKE_CXX_STANDARD 20)

add_executable(CPP_2048
        src/main.cpp
        src/controller/GameController.cpp
        src/model/Board.cpp
        src/view/View.cpp
)

add_executable(run_tests
        tests/test_board.cpp
        tests/catch.cpp
        src/model/Board.cpp
)