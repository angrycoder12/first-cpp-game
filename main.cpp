#include <iostream>
#include <cstdio>
#include <termios.h>
#include <unistd.h>
#include <cstdlib>

// Variables used:
    int x = 8;

    int xdrawn = 8;
    
    int y;

    int ydrawn;

    int worldsize = 16;

struct termios orig_termios;

void disableRawMode() {
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}

void enableRawMode() {
  tcgetattr(STDIN_FILENO, &orig_termios);
  atexit(disableRawMode);
  struct termios raw = orig_termios;
  raw.c_lflag &= ~(ECHO | ICANON);
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}


void drawPlayer(){
    std::cout << '\n';
    while (xdrawn < x) { 
        std::cout << " ";
        xdrawn++;
    }
    std::cout << "+";
}

void drawMap() {
    std::cout << '\n' << "=================";
}

int main(){
    enableRawMode();

    while (true){

    int key;
    key = getchar();
    
    if (key == 'w' || key == 'a' || key == 's' || key == 'd' ){
        if (key == 'w'){
            system("clear");
            std::cout << "not implemented yet";
            ydrawn = 0;
            break;
        }
        if (key == 'a' && x > 0){
            system("clear");
            xdrawn = 0;
            x--;
            drawPlayer();
            drawMap();
        }
        if (key == 's'){
            system("clear");
            ydrawn = 0;
            std::cout << "not implemented yet";
            break;
        }
        if (key == 'd' && x < worldsize){
            system("clear");
            xdrawn = 0;
            x++;
            drawPlayer();
            drawMap();
        }


} else if (key == 57){
    break;
}
}
    disableRawMode();
    std::cout << '\n' << "stopped the program" << '\n';

    return 0;
}
