#include "game.hpp"
#include <iostream>
#include <cstdio>

#ifdef _WIN32
#include <conio.h>
char read_char() {
    return _getch();
}
bool kb_hit(){
    return _kbhit();
}
void enable_raw_mode() {}
void disable_raw_mode() {}
#else
//termios version here
#include <termios.h>
#include <unistd.h>
#include <sys/select.h>
//unistd helps in STDIN_FILENO and so.
termios original_termios;

void enable_raw_mode(){
    tcgetattr(STDIN_FILENO , &original_termios);
    termios raw = original_termios;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW , &raw);
}

void disable_raw_mode(){
    tcsetattr(STDIN_FILENO , TCSANOW , &original_termios);
}

bool kb_hit(){
    timeval tv{};
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO , &fds);
    tv.tv_sec = 0;
    tv.tv_usec = 0;
    return select(STDIN_FILENO + 1 , &fds , nullptr , nullptr , &tv) > 0;
}

char read_char() {
    return std::getchar();
}
#endif

void handle_input(int ch) {
    switch (ch) {
    case 'w':
        if(dir_y!= 1){
            dir_x = 0;
            dir_y = -1;
        }
        break;
    case 's':
        if(dir_y != -1){
            dir_x = 0; 
            dir_y = 1;
        }
        break;
    case 'a':
        if(dir_x != 1){
            dir_x = -1; 
            dir_y = 0;
        }
        break;
    case 'd':
        if(dir_x != -1){
            dir_x = 1;
            dir_y = 0;
        }
        break;
    case '0':
        gameOver = true;
        break;
    }
}
