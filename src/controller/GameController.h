//
// Created by ondre on 11.10.2025.
//

#ifndef CPP_2048_GAMECONTROLLER_H
#define CPP_2048_GAMECONTROLLER_H


class GameController {
    bool running;

public:
    GameController();
    void run();
    void handleInput();
};

#endif