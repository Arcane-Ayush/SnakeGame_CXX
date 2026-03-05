#include "game.hpp"

void move_snake(int delta_x, int delta_y) {
    int snake_len = snake.part.size();
    for (int i = snake_len - 1; i > 0; i--) {
        //and part is already getting updated..
        snake.part[i].x = snake.part[i - 1].x;
        snake.part[i].y = snake.part[i - 1].y;
    }
    snake.part[0].x += delta_x;
    snake.part[0].y += delta_y;
}

void check_collision(){
    int head_x = snake.part[0].x;
    int head_y = snake.part[0].y;
    int snake_len = snake.part.size();

    if(head_x == 0|| head_y == 0 || head_x == cols -1 || head_y == rows-1 ){
        board[head_y*cols + head_x] = 'x';
        gameOver = true;
    }
    //self collision
    for(int i = 1; i < snake_len ; i++){
        if(snake.part[i].x == head_x && snake.part[i].y == head_y){
            board[head_y*cols + head_x] = 'z';
            gameOver = true;
            score = 0;
        }
    }
}