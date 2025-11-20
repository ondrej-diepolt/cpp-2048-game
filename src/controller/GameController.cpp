//
// Created by ondre on 11.10.2025.
//

#include "GameController.h"
#include "iostream"


GameController::GameController() : running(true), board(), view() {
}

void GameController::run() {
    view.gameStart();
    while (running) {
        view.render(board);
        if (board.isGameWon()) {
            std::cout << "Game Won" << std::endl;
            running = false;
            break;
        }

        if (board.isGameOver()) {
            view.gameOver();
            running = false;
            break;
        }

        handleInput();
    }

}

void GameController::handleInput() {
    char input;
    std::cin >> input;

    switch (input) {
        case 'w': case 'W':
            board.move(Direction::UP);
            break;
        case 's': case 'S':
            board.move(Direction::DOWN);
            break;
        case 'a': case 'A':
            board.move(Direction::LEFT);
            break;
        case 'd': case 'D':
            board.move(Direction::RIGHT);
            break;
        case 'q': case 'Q':
            running = false;
            break;
        default:
            view.invalidInput();

    }
}