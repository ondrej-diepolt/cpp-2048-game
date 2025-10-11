//
// Created by ondre on 11.10.2025.
//

#include "GameController.h"


GameController::GameController() : running(true) {
    Board board;
    View view;

}

void GameController::run() {
    while (running) {
        view.render(board);

        handleInput();

        if (board.isGameOver()) {
            running = false;
        }
    }

}

void GameController::handleInput() {
    char input;
    std::cin >> input;

    if (input == 'q' || input == 'Q') {
        running = false;
    }

    //TODO
}