//
// Created by ondre on 11.10.2025.
//

#ifndef CPP_2048_BOARD_H
#define CPP_2048_BOARD_H
#include <random>
#include <utility>


class Board {
private:
    static const int SIZE = 4;
    int grid[SIZE][SIZE];
    int score;

    // Random number generator
    std::random_device rd;
    std::mt19937 gen;

public:
    Board();
    int getCell(int row, int col) const;
    int getSize() const;
    int getScore() const;
    int getGrid() const;


    bool isGameOver() const;
    int getRandomNumber(int max);
    std::pair<int,int> getRandomTile();

};


#endif //CPP_2048_BOARD_H