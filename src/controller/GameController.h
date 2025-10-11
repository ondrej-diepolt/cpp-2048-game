//
// Created by ondre on 11.10.2025.
//

#ifndef CPP_2048_GAMECONTROLLER_H
#define CPP_2048_GAMECONTROLLER_H
#include "../model/Board.h"
#include "../view/View.h"

class GameController {
private:
    Board board;
    View view;
    bool running;

public:
    GameController();
    void run();
    void handleInput();
};

#endif