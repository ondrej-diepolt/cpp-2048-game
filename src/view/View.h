//
// Created by ondre on 11.10.2025.
//

#ifndef CPP_2048_VIEW_H
#define CPP_2048_VIEW_H
#include "../model/Board.h"
#include <iostream>


class View {
    public:
    View();
    void render(const Board& board) const;
    void invalidInput() const;
    void gameOver() const;
    void gameStart() const;
};


#endif //CPP_2048_VIEW_H