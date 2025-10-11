//
// Created by ondre on 11.10.2025.
//

#include "View.h"
#include <iostream>


View::View() {

}

void View::render(const Board& board) const {
    int size = board.getSize();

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
