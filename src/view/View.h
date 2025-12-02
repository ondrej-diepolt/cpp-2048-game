//
// Created by ondre on 11.10.2025.
//

#ifndef CPP_2048_VIEW_H
#define CPP_2048_VIEW_H

#include "../model/Board.h"

//2048 colors
#define COLOR_RESET     "\x1B[0m"
#define COLOR_EMPTY     "\x1B[48;5;235m\x1B[38;5;250m"
#define COLOR_2         "\x1B[48;5;231m\x1B[38;5;238m"
#define COLOR_4         "\x1B[48;5;229m\x1B[38;5;238m"
#define COLOR_8         "\x1B[48;5;216m\x1B[38;5;255m"
#define COLOR_16        "\x1B[48;5;209m\x1B[38;5;255m"
#define COLOR_32        "\x1B[48;5;203m\x1B[38;5;255m"
#define COLOR_64        "\x1B[48;5;197m\x1B[38;5;255m"
#define COLOR_128       "\x1B[48;5;227m\x1B[38;5;238m"
#define COLOR_256       "\x1B[48;5;226m\x1B[38;5;238m"
#define COLOR_512       "\x1B[48;5;220m\x1B[38;5;238m"
#define COLOR_1024      "\x1B[48;5;214m\x1B[38;5;238m"
#define COLOR_2048      "\x1B[48;5;208m\x1B[38;5;238m"
#define COLOR_SUPER     "\x1B[48;5;202m\x1B[38;5;255m"
#define COLOR_HEADER    "\x1B[38;5;220m\x1B[1m"
#define COLOR_SCORE     "\x1B[38;5;208m"
#define COLOR_BORDER    "\x1B[38;5;240m"
#define COLOR_RED   "\x1B[91m"
#define COLOR_GREEN "\x1B[92m"


class View {
    const char* getColorForValue(int value) const;
public:
    View();
    void render(const Board& board) const;
    void invalidInput() const;
    void gameOver() const;
    void gameWon()const;
};


#endif //CPP_2048_VIEW_H