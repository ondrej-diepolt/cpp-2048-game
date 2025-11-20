//
// Created by ondre on 11.10.2025.
//

#include "View.h"
#include <iostream>


View::View() {

}

void View::render(const Board& board) const {
    int size = board.getSize();

    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif

    std::cout << std::endl;
    std::cout << "Score: " << board.getScore() << "\n\n";

    size_t max_length = 0;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            int value = board.getCell(i, j);
            size_t length = std::to_string(value).length();
            if (max_length < length) {
                max_length = length;
            }
        }
    }

    size_t row_length = (max_length + 2) * size;
    row_length += (size + 1);
    for (size_t i = 0; i < row_length; i++) {
        std::cout << "-";
    }

    std::cout << std::endl;

    for (size_t i = 0; i < size; i++) {
        std::cout << "|";

        for (size_t j = 0; j < size; j++) {
            int value = board.getCell(i, j);
            size_t curr_length = std::to_string(value).length();

            for (size_t k = 0; k < (max_length - curr_length); k++) {
                std::cout << " ";
            }

            std::cout << " " << value << " ";
            std::cout << "|";
        }

        std::cout << std::endl;
    }

    for (size_t i = 0; i < row_length; i++) {
        std::cout << "-";
    }

    std::cout << std::endl;


}

void View::invalidInput() const{
    std::cout << "Invalid input" << "\n";
    std::cout << "Use WASD for movements" << "\n";
}

void View::gameStart()const {
    std::cout << "\n";
    // std::cout << " .─────.   .────.      .───.    .─────. "  << "\n";
    // std::cout << "╱ ,─.   ╲ ╱  ..  ╲    ╱ .  │   ╱  .─.  ╲"  << "\n";
    // std::cout << "'─'  │  │.  ╱  ╲  .  ╱ ╱│  │  │   ╲_.' ╱"  << "\n";
    // std::cout << "   .'  ╱ │  │  '  │ ╱ ╱ │  │_  ╱  .─. '."  << "\n";
    // std::cout << " .'  ╱__ '  ╲  ╱  '╱  '─'    ││  │   │  │"  << "\n";
    // std::cout << "│       │ ╲  `'  ╱ `────│  │─' ╲  '─'  ╱"  << "\n";
    // std::cout << "`───────'  `───''       `──'    `────''"  << "\n";

}

void View::gameOver()const {
    //Font: BIG https://patorjk.com/software/taag/#p=display&f=Big&t=Game+Over&x=none&v=4&h=4&w=80&we=false
    // std::cout << "\n";
    // std::cout << "  _____                         ____"  << "\n";
    // std::cout << " ╱ ____│                       ╱ __ ╲"  << "\n";
    // std::cout << "│ │  __  __ _ _ __ ___   ___  │ │  │ │_   _____ _ __"  << "\n";
    // std::cout << "│ │ │_ │╱ _` │ '_ ` _ ╲ ╱ _ ╲ │ │  │ ╲ ╲ ╱ ╱ _ ╲ '__│"  << "\n";
    // std::cout << "│ │__│ │ (_│ │ │ │ │ │ │  __╱ │ │__│ │╲ V ╱  __╱ │"  << "\n";
    // std::cout << " ╲_____│╲__,_│_│ │_│ │_│╲___│  ╲____╱  ╲_╱ ╲___│_│"  << "\n";
    // std::cout << ""  << "\n";

}
