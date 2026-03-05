#pragma once
//as this file is going to be included at multiple places we are adding pragma once.
#include <vector>

constexpr int cols{20};
constexpr int rows{20};

extern bool gameOver;
extern int food_x, food_y;
extern int dir_x, dir_y;
extern char board[cols * rows];
extern int score;

struct SnakePart {
    int x, y;
};

struct Snake {
    std::vector<SnakePart> part;

    Snake(int size) : part(size) {
    }
};

extern Snake snake;

void fill_board();
void print_board();
void draw_snake();
void draw_food();

void move_snake(int delta_x, int delta_y);
void check_collision();

void food_spawn();
void food_consumed();

void print_score();

void enable_raw_mode();
void disable_raw_mode();
bool kb_hit();
char read_char();
void handle_input(int ch);
