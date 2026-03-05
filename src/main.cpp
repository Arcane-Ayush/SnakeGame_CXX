#include <cstdlib>
#include <chrono>
#include <thread>
#include <ctime>
#include <iostream>
#include "game.hpp"

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    snake.part[0].x = 7;
    snake.part[0].y = 7;
    snake.part[1].x = 6;
    snake.part[1].y = 7;
    snake.part[2].x = 5;
    snake.part[2].y = 7;

    food_spawn();

    // setup input handling based on platform
    #ifndef _WIN32
        enable_raw_mode();
    #endif

    while (!gameOver) {
        print_score();
        fill_board();
        
        while(kb_hit()){
            int ch = read_char();
            handle_input(ch);
        };
        
        move_snake(dir_x , dir_y);
        draw_snake();
        food_consumed();
        draw_food();
        check_collision();
        
        if(gameOver){
            print_board();
            break;
        };
        
        print_board();
        
        std::this_thread::sleep_for(std::chrono::milliseconds(250));
        std::cout << "\033[2J\033[1;1H"<<std::flush;
    }

    #ifndef _WIN32
        disable_raw_mode(); 
    #endif
    
    std::cout<<"GameOver! Press Enter to exit.\n";
    std::cin.get();
    
    return 0;
}