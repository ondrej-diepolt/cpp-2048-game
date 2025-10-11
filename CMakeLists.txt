cmake_minimum_required(VERSION 4.0)
project(CPP_2048)

set(CMAKE_CXX_STANDARD 20)

add_executable(CPP_2048 src/main.cpp
        src/controller/GameController.cpp
        src/controller/GameController.h
        src/model/Board.cpp
        src/model/Board.h
        src/view/View.cpp
        src/view/View.h
)
