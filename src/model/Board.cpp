//
// Created by ondre on 11.10.2025.
//

#include "Board.h"
#include <random>
#include <cstring>

Board::Board() : gen(rd()), score(0) {

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }

    addRandomTile();
    addRandomTile();
}

void Board::move(Direction dir) {
    int temp[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            temp[i][j] = grid[i][j];
        }
    }

    switch (dir) {
        case Direction::UP:
            rotateClockwise();
            moveRight();
            rotateCounterClockwise();
            break;
        case Direction::DOWN:
            rotateCounterClockwise();
            moveRight();
            rotateClockwise();
            break;
        case Direction::LEFT:
            rotateCounterClockwise();
            rotateCounterClockwise();
            moveRight();
            rotateCounterClockwise();
            rotateCounterClockwise();
            break;
        case Direction::RIGHT:
            moveRight();
            break;
    }

    if (std::memcmp(temp, grid, sizeof(temp)) != 0) {
        addRandomTile();
    }

}

void Board::moveRight() {
    compressRight();
    mergeRight();
    compressRight();
}

void Board::compressRight() {
    for (int row = 0; row < SIZE; row++) {
        int temp[SIZE] = {0};
        int pos = SIZE - 1;

        for (int col = SIZE - 1; col >= 0; col--) {
            if (grid[row][col] != 0) {
                temp[pos--] = grid[row][col];
            }
        }

        for (int col = 0; col < SIZE; col++) {
            grid[row][col] = temp[col];
        }
    }
}

void Board::mergeRight() {
    for (int row = 0; row < SIZE; row++) {
        for (int col = SIZE - 1; col > 0; col--) {
            if (grid[row][col] != 0 && grid[row][col] == grid[row][col - 1]) {
                score += grid[row][col];

                grid[row][col] = grid[row][col] + grid[row][col - 1];
                grid[row][col - 1] = 0;

                if (grid[row][col] == 2048) {
                    gameWon = true;
                }

            }
        }
    }
}

void Board::rotateClockwise() {
    int temp[SIZE][SIZE];

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            temp[j][SIZE - 1 - i] = grid[i][j];
        }
    }

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = temp[i][j];
        }
    }
}

void Board::rotateCounterClockwise() {
    int temp[SIZE][SIZE];

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            temp[SIZE - 1 - j][i] = grid[i][j];
        }
    }

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = temp[i][j];
        }
    }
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

bool Board::isGameWon() const {
    return gameWon;
}

std::pair<int,int> Board::getRandomFreeTile() {
    std::vector<std::pair<int,int>> freeTiles;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 0) {
                freeTiles.push_back({i, j});
            }
        }
    }

    int randomIndex = getRandomNumber(freeTiles.size() - 1);
    return freeTiles[randomIndex];
}

int Board::getRandomNumber(int max) {
    std::uniform_int_distribution<> dist(0, max);
    return dist(gen);
}

void Board::addRandomTile() {
    std::pair<int, int> free_tile = getRandomFreeTile();
    int rng = getRandomNumber(9);
    if (rng == 6) {
        grid[free_tile.first][free_tile.second] = 4;
    } else {
        grid[free_tile.first][free_tile.second] = 2;
    }
}

void Board::setCell(int row, int col, int value) {
    grid[row][col] = value;
}

void Board::setGrid(int newGrid[4][4]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = newGrid[i][j];
        }
    }
}

void Board::clearGrid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}