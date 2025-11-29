#include <iostream>
#include "controller/GameController.h"

// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.
int main(int argc, char* argv[]) {

    if (argc > 1) {
        std::string arg = argv[1];
        if (arg == "--help" || arg == "-h") {
            std::cout << "2048 Game\n";
            std::cout << "Merge block with same value using movement controls\n";
            std::cout << "Win by achieving block with value 2048\n";
            std::cout << "Controls:\n";
            std::cout << "  W/w - Move up\n";
            std::cout << "  S/s - Move down\n";
            std::cout << "  A/a - Move left\n";
            std::cout << "  D/d - Move right\n";
            std::cout << "  Q/q - Quit game\n";
            std::cout << "Press Enter after each move to confirm\n";
            return 0;
        }
    }

    GameController controller;
    controller.run();
    return 0;
}