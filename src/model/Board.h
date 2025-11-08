//
// Created by ondre on 11.10.2025.
//

#ifndef CPP_2048_BOARD_H
#define CPP_2048_BOARD_H
#include <random>
#include <utility>

enum class Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT,
};

class Board {
private:
    static const int SIZE = 4;
    int grid[SIZE][SIZE];
    int score = 0;
    bool gameWon = false;

    // Random number generator
    std::random_device rd;
    std::mt19937 gen;

public:
    Board();
    int getCell(int row, int col) const;
    int getSize() const;
    int getScore() const;
    bool isGameWon() const;
    void addRandomTile();

    //Movements
    void move(Direction dir);
    void moveRight();
    void compressRight();
    void mergeRight();
    void rotateClockwise();
    void rotateCounterClockwise();


    bool isGameOver() const;
    int getRandomNumber(int max);
    std::pair<int,int> getRandomFreeTile();

    //Methods for testing
    void setCell(int row, int col, int value);
    void setGrid(int newGrid[4][4]);
    void clearGrid();

};


#endif //CPP_2048_BOARD_H