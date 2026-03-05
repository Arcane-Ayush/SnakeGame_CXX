#include "game.hpp"

//modern C++ initialization
bool gameOver{false};
int food_x{0}, food_y{0};
int dir_x{1}, dir_y{0};
char board[cols * rows];
int score{0};
Snake snake(3);