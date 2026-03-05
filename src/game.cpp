#include "game.hpp"
#include <cstdlib>
#include <iostream>

void food_spawn() {
    bool invalid{};
    do {
        invalid = false;
        food_x = rand() % (cols - 2) + 1;
        food_y = rand() % (rows - 2) + 1;

        for (int i = 0; i < snake.part.size(); i++) {
            if (snake.part[i].x == food_x && snake.part[i].y == food_y) {
                invalid = true;
                break;
            }
        }
    } while (invalid);
}

void food_consumed() {
    int snake_len = snake.part.size();
    if (snake.part[0].y == food_y && snake.part[0].x == food_x) {
        food_spawn();
        SnakePart newTail;
        newTail.x = snake.part[snake_len - 1].x;
        newTail.y = snake.part[snake_len - 1].y;
        snake_len++;
        snake.part.push_back(newTail);
        score+=10;
    }
}

void print_score(){
    std::cout << "Score : "<< score <<"\n"<<std::endl;
}