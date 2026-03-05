#include "game.hpp"
#include <iostream>
#include <iomanip>

void fill_board() {
    int x, y;
    for (y = 0; y < rows; y++) {
        for (x = 0; x < cols; x++) {
            if (x == 0 || y == 0 || x == cols - 1 || y == rows - 1) {
                board[y * cols + x] = '#';
            } else {
                board[y * cols + x] = ' ';
            }
        }
    }
}

void print_board() {
    int x, y;
    for (y = 0; y < rows; y++) {
        for (x = 0; x < cols; x++) {
            std::cout << std::setw(2) << board[y * cols + x];
        }
        std::cout << std::endl;
    }
}

void draw_snake() {
    int i;
    int snake_len = snake.part.size();
    for (i = snake_len - 1; i > 0; i--) {
        board[snake.part[i].y * cols + snake.part[i].x] = '+';
    }
    //for head
    board[snake.part[0].y * cols + snake.part[0].x] = '%';
}

void draw_food() {
    board[food_y * cols + food_x] = '@';
}