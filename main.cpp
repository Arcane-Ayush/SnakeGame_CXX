// #include <curses.h> // for input -- getch() equivalent for linux unix system.
// kb_hit implementation is from online.. reference gotta look it up completely over and over.
#include <cstdlib>
#include <chrono>
#include <thread>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>

#ifdef _WIN32
#include <conio.h>
char getch() {
    return _getch();
}
bool kb_hit(){
    return _kbhit();
}
#else
//termios version here
#include <termios.h>
#include <unistd.h>
#include <sys/select.h>
//unistd helps in STDIN_FILENO and so.
termios original_termios;

void enable_raw_mode(){
    tcgetattr(STDIN_FILENO , &original_termios);
    //using the referenced one.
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
    //start and end time for wait.
    tv.tv_sec = 0;
    tv.tv_usec = 0;

    return select(STDIN_FILENO + 1 , &fds , nullptr , nullptr , &tv) > 0;
}

char getch() {
    return std::getchar();
}
#endif

//NOTE: it's here...
constexpr int cols{20};
constexpr int rows{20};
bool gameOver = false;
int food_x, food_y;
int dir_x = 1 , dir_y = 0;

//instead of making a 2D array we are doing this.
char board[cols * rows];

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

struct SnakePart {
    int x, y;
};

struct Snake {
    // int length;
    // SnakePart part[];
    std::vector<SnakePart> part;

    Snake(int size) : part(size) {
    }
};

Snake snake(3);

void draw_snake() {
    int i;
    int snake_len = snake.part.size();
    for (i = snake_len - 1; i > 0; i--) {
        board[snake.part[i].y * cols + snake.part[i].x] = '+';
    }
    //for head
    board[snake.part[0].y * cols + snake.part[0].x] = '%';
}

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
            // return true;
        }
    }
}

void food_spawn() {
    bool invalid{};
    do {
        //had forgot to add the false here.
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
    }
}

void draw_food() {
    board[food_y * cols + food_x] = '@';
}

void handle_input(int ch) {
    //I think will make two variables.. to compare last input and next input..
    // static int prev_ch = 0; //retaining the value.
    // if(ch!= prev_ch){
    switch (ch) {
    case 'w':
    //the if to prevent the 180 degree turn.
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
    // }
    // prev_ch = ch;
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    snake.part[0].x = 7;
    snake.part[0].y = 7;
    snake.part[1].x = 6;
    snake.part[1].y = 7;
    snake.part[2].x = 5;
    snake.part[2].y = 7;

    food_spawn();
    //just to fix read_input.


    #ifndef _WIN32
        enable_raw_mode();
    #endif

    while (!gameOver) {
        fill_board();
        //kb_hit on windows would work just fine but gotta understand the linux one properly over and over.
        while(kb_hit()){
            int ch = getch();
            handle_input(ch);
        };
        move_snake(dir_x , dir_y);
        draw_snake();
        //now I have given them velocity.
        food_consumed();
        draw_food();
        //had made check_collision bool but then thought gameOver had no use..
        //so just changed back.
        //and the if is just to avoid that read_input.
        check_collision();
        if(gameOver){
            print_board();
            break;
        };
        print_board();
        //setting the frames in a way 
        std::this_thread::sleep_for(std::chrono::milliseconds(250));
        //ANSII ESCAPE SEQUENCE
        std::cout << "\033[2J\033[1;1H"<<std::flush;
    }

    #ifndef _WIN32
        disable_raw_mode(); 
    #endif
    std::cout<<"GameOver!\n";
    std::cin.get();
}