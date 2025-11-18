#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "../src/model/Board.h"

// Test 1 - Init test
TEST_CASE("Board initialization", "[board]") {
    Board board;
    REQUIRE(board.getSize() == 4);
    REQUIRE(board.getScore() == 0);
    REQUIRE_FALSE(board.isGameWon());

    int non_zero_count = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (board.getCell(i, j) != 0) {
                non_zero_count++;
            }
        }
    }
    REQUIRE(non_zero_count == 2);
}

// Test 2 - rotate function testing
TEST_CASE("Rotate clockwise", "[board]") {
    Board board;
    board.clearGrid();
    
    // Test state
    // 1 2 3 4
    // 5 6 7 8
    // 0 0 0 0
    // 0 0 0 0
    int testGrid[4][4] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    };
    board.setGrid(testGrid);
    
    board.rotateClockwise();

    // 0 0 5 1
    // 0 0 6 2
    // 0 0 7 3
    // 0 0 8 4
    REQUIRE(board.getCell(0, 0) == 0);
    REQUIRE(board.getCell(0, 3) == 1);
    REQUIRE(board.getCell(1, 3) == 2);
    REQUIRE(board.getCell(3, 2) == 8);
}


// Compressing right test
TEST_CASE("Compress right", "[board]") {
    Board board;
    board.clearGrid();
    
    // 2 0 0 4  ->  0 0 2 4
    // 0 2 0 0  ->  0 0 0 2
    int testGrid[4][4] = {
        {2, 0, 0, 4},
        {0, 2, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    };
    board.setGrid(testGrid);
    
    board.compressRight();
    
    REQUIRE(board.getCell(0, 2) == 2);
    REQUIRE(board.getCell(0, 3) == 4);
    REQUIRE(board.getCell(1, 3) == 2);
}

// Test merging right
TEST_CASE("Merge right - same values", "[board]") {
    Board board;
    board.clearGrid();

    // 0 0 2 2  ->  0 0 0 4 (a score += 2)
    // 0 0 4 4  ->  0 0 0 8 (a score += 4)
    int testGrid[4][4] = {
        {0, 0, 2, 2},
        {0, 0, 4, 4},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    };
    board.setGrid(testGrid);
    
    int initialScore = board.getScore();
    board.mergeRight();
    
    REQUIRE(board.getCell(0, 3) == 4);
    REQUIRE(board.getCell(0, 2) == 0);
    REQUIRE(board.getCell(1, 3) == 8);
    REQUIRE(board.getScore() == initialScore + 2 + 4);
}

// Test winning
TEST_CASE("Game won when 2048 reached", "[board]") {
    Board board;
    board.clearGrid();

    int testGrid[4][4] = {
        {0, 0, 1024, 1024},
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    };
    board.setGrid(testGrid);
    
    REQUIRE_FALSE(board.isGameWon());

    //Move left
    board.move(Direction::LEFT);
    
    REQUIRE(board.isGameWon());
    REQUIRE(board.getCell(0, 0) == 2048);
}

// Test GameOver
TEST_CASE("Game over - full board, no moves", "[board]") {
    Board board;
    board.clearGrid();

    int testGrid[4][4] = {
        {2, 4, 2, 4},
        {4, 2, 4, 2},
        {2, 4, 2, 4},
        {4, 2, 4, 2}
    };
    board.setGrid(testGrid);
    
    REQUIRE(board.isGameOver());
}

// Test full board but not gameOver
TEST_CASE("Game not over - moves available", "[board]") {
    Board board;
    board.clearGrid();
    
    SECTION("Empty cell available") {
        int testGrid[4][4] = {
            {2, 4, 2, 0},
            {4, 2, 4, 2},
            {2, 4, 2, 4},
            {4, 2, 4, 2}
        };
        board.setGrid(testGrid);
        REQUIRE_FALSE(board.isGameOver());
    }
    
    SECTION("Mergeable cells available") {
        int testGrid[4][4] = {
            {2, 2, 4, 8},
            {4, 8, 2, 4},
            {2, 4, 8, 2},
            {4, 2, 4, 8}
        };
        board.setGrid(testGrid);
        REQUIRE_FALSE(board.isGameOver());
    }
}

//Move up function
TEST_CASE("Complete move operation - UP", "[board]") {
    Board board;
    board.clearGrid();

    // 2  4  0  2         4  4  2  2
    // 2  0  2  0    ->   0  0  0  0
    // 0  0  0  0         0  0  0  0
    // 0  0  0  0         0  0  0  0

    int testGrid[4][4] = {
        {2, 4, 0, 2},
        {2, 0, 2, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    };
    board.setGrid(testGrid);

    board.move(Direction::UP);

    REQUIRE(board.getCell(0, 0) == 4);
    REQUIRE(board.getCell(0, 1) == 4);
    REQUIRE(board.getCell(0, 2) == 2);
    REQUIRE(board.getCell(0, 3) == 2);
}

// Test move DOWN
TEST_CASE("Complete move operation - DOWN", "[board]") {
    Board board;
    board.clearGrid();

    // 2  0  0  2         0  0  0  0
    // 2  4  2  0    ->   0  0  0  0
    // 8  2  0  2         4  4  0  2
    // 8  0  0  2         16  2  2  4
    int testGrid[4][4] = {
        {2, 0, 0, 2},
        {2, 4, 2, 0},
        {8, 2, 0, 2},
        {8, 0, 0, 2}
    };
    board.setGrid(testGrid);

    board.move(Direction::DOWN);

    // Row 2 checks (second from the bottom)
    REQUIRE(board.getCell(2, 0) == 4);
    REQUIRE(board.getCell(2, 1) == 4);
    // 2,2 could be 0 or newly spawned tile
    REQUIRE(board.getCell(2, 3) == 2);

    // bottom row
    REQUIRE(board.getCell(3, 0) == 16);
    REQUIRE(board.getCell(3, 1) == 2);
    REQUIRE(board.getCell(3, 2) == 2);
    REQUIRE(board.getCell(3, 3) == 4);

}

// Test not adding tile after move where board does not change
TEST_CASE("Move adds tile only when board changes", "[board]") {
    Board board;
    board.clearGrid();

    SECTION("Board change -> Add tile") {
        int testGrid[4][4] = {
            {2, 0, 0, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        };
        board.setGrid(testGrid);

        board.move(Direction::RIGHT);

        int countAfter = 0;
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                if (board.getCell(i, j) != 0) countAfter++;
            }
        }

        REQUIRE(countAfter == 2);
    }

    SECTION("Board no-change -> Do not add tile") {
        int testGrid[4][4] = {
            {0, 0, 0, 2},
            {0, 0, 0, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        };
        board.setGrid(testGrid);

        board.move(Direction::RIGHT);

        int countAfter = 0;
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                if (board.getCell(i, j) != 0) countAfter++;
            }
        }

        REQUIRE(countAfter == 1);
        REQUIRE(board.getCell(0, 3) == 2);
    }
}