//
// Created by ondre on 11.10.2025.
//

#include "Board.h"
#include <random>

Board::Board() : gen(rd()), score(0) {

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }

    std::pair<int, int> first_num = getRandomTile();
    grid[first_num.first][first_num.second] = 2;
    std::pair<int, int> second_num = getRandomTile();
    grid[second_num.first][second_num.second] = 2;
}

int Board::getCell(int row, int col) const {
    return grid[row][col];
}

int Board::getSize() const {
    return SIZE;
}

int Board::getScore() const {
    return score;
}

bool Board::isGameOver() const {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {

            if (grid[i][j] == 0) {
                return false;
            }

            if (j < SIZE - 1 && grid[i][j] == grid[i][j+1]) {
                return false;
            }

            if (i < SIZE - 1 && grid[i][j] == grid[i+1][j]) {
                return false;
            }
        }
    }

    return true;
}

std::pair<int,int> Board::getRandomTile() {
    int row, col;
    do {
        row = getRandomNumber(SIZE - 1);
        col = getRandomNumber(SIZE - 1);
    } while (grid[row][col] != 0);

    return std::make_pair(row, col);
}

int Board::getRandomNumber(int max) {
    std::uniform_int_distribution<> dist(0, max);
    return dist(gen);
}