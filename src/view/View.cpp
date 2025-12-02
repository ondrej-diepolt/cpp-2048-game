//
// Created by ondre on 11.10.2025.
//

#include "View.h"
#include <iostream>
#include <iomanip>


View::View() {

}

const char* View::getColorForValue(int value) const {
    switch (value) {
        case 0:    return COLOR_EMPTY;
        case 2:    return COLOR_2;
        case 4:    return COLOR_4;
        case 8:    return COLOR_8;
        case 16:   return COLOR_16;
        case 32:   return COLOR_32;
        case 64:   return COLOR_64;
        case 128:  return COLOR_128;
        case 256:  return COLOR_256;
        case 512:  return COLOR_512;
        case 1024: return COLOR_1024;
        case 2048: return COLOR_2048;
        default:   return COLOR_SUPER;
    }
}

void View::render(const Board& board) const {
    int size = board.getSize();


    std::cout << "\033[2J\033[H" << std::flush;

    // std::cout << "Score: " << board.getScore() << "\n\n";
    std::cout << COLOR_HEADER << "╔════════════════════════════╗" << COLOR_RESET << "\n";
    std::cout << COLOR_HEADER << "║" << COLOR_RESET << "         2048 GAME          "
              << COLOR_HEADER << "║" << COLOR_RESET << "\n";
    std::cout << COLOR_HEADER << "╠════════════════════════════╣" << COLOR_RESET << "\n";
    std::cout << COLOR_HEADER << "║" << COLOR_RESET << "  Score: " << COLOR_SCORE
              << std::setw(6) << board.getScore() << COLOR_RESET << "            "
              << COLOR_HEADER << " ║" << COLOR_RESET << "\n";
    std::cout << COLOR_HEADER << "╚════════════════════════════╝" << COLOR_RESET << "\n\n";

    size_t max_length = 4;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            int value = board.getCell(i, j);
            size_t length = std::to_string(value).length();
            if (max_length < length) {
                max_length = length;
            }
        }
    }

    std::cout << "┌";
    for (int j = 0; j < size; j++) {
        for (size_t k = 0; k < max_length + 2; k++) {
            std::cout << "─";
        }
        if (j < size - 1) std::cout << "┬";
    }
    std::cout << "┐";

    std::cout << std::endl;

    for (size_t i = 0; i < size; i++) {
        std::cout << "│";

        for (size_t j = 0; j < size; j++) {
            int value = board.getCell(i, j);
            size_t curr_length = std::to_string(value).length();

            const char* color = getColorForValue(value);
            std::cout << color;

            for (size_t k = 0; k < (max_length - curr_length); k++) {
                std::cout << " ";
            }

            if (value == 0) {
                std::cout << "   ";

            } else {
                std::cout << " " << value << " ";
            }

            std::cout << COLOR_RESET;
            std::cout << "│";
        }

        std::cout << std::endl;

        if (i < size - 1) {
            std::cout << "├";
            for (int j = 0; j < size; j++) {
                for (size_t k = 0; k < max_length + 2; k++) {
                    std::cout << "─";
                }
                if (j < size - 1) std::cout << "┼";
            }
            std::cout << "┤" << std::endl;
        }
    }

    std::cout << "└";
    for (int j = 0; j < size; j++) {
        for (size_t k = 0; k < max_length + 2; k++) {
            std::cout << "─";
        }
        if (j < size - 1) std::cout << "┴";
    }
    std::cout << "┘" << std::endl;


}

void View::invalidInput() const{
    std::cout << "Invalid input" << "\n";
    std::cout << "Use WASD for movements" << "\n";
}

void View::gameOver()const {
    // Font: BIG https://patorjk.com/software/taag/#p=display&f=Big&t=Game+Over&x=none&v=4&h=4&w=80&we=false
     std::cout << "\n";
    std::cout << COLOR_RED;
     std::cout << "  _____                         ____"  << "\n";
     std::cout << " ╱ ____│                       ╱ __ ╲"  << "\n";
     std::cout << "│ │  __  __ _ _ __ ___   ___  │ │  │ │_   _____ _ __"  << "\n";
     std::cout << "│ │ │_ │╱ _` │ '_ ` _ ╲ ╱ _ ╲ │ │  │ ╲ ╲ ╱ ╱ _ ╲ '__│"  << "\n";
     std::cout << "│ │__│ │ (_│ │ │ │ │ │ │  __╱ │ │__│ │╲ V ╱  __╱ │"  << "\n";
     std::cout << " ╲_____│╲__,_│_│ │_│ │_│╲___│  ╲____╱  ╲_╱ ╲___│_│"  << "\n";
     std::cout << COLOR_RESET;
     std::cout << ""  << "\n";

}

void View::gameWon()const {
    std::cout << COLOR_RED;
    std::cout << "   _____                       __          __           \n";
    std::cout << "  / ____|                      \\ \\        / /           \n";
    std::cout << " | |  __  __ _ _ __ ___   ___   \\ \\  /\\  / /__  _ __   \n";
    std::cout << " | | |_ |/ _` | '_ ` _ \\ / _ \\   \\ \\/  \\/ / _ \\| '_ \\  \n";
    std::cout << " | |__| | (_| | | | | | |  __/    \\  /\\  / (_) | | | | \n";
    std::cout << "  \\_____|\\__,_|_| |_| |_|\\___|     \\/  \\/ \\___/|_| |_| \n";
    std::cout << COLOR_RESET;

}
