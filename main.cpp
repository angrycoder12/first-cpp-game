#include <iostream>
#include <cstdio>
#include <termios.h>
#include <unistd.h>
#include <cstdlib>

// Variables used:
    int playerlayer;
    
    int x = 20;

    int xdrawn = 40;
    
    int y;

    int ydrawn;

    int worldsize = 40;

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


void drawPlayer() {
    playerlayer = 0;
    for (int row = 0; row < 2; row++) {
        std::cout << '\n';
        xdrawn = 0;

        while (xdrawn < x) {
            std::cout << " ";
            xdrawn++;
        }
        if (playerlayer == 0){
        std::cout << "●";
        playerlayer++;
        } else {
            std::cout << "|";
        }
    }
}

void drawMap() {
    std::cout << '\n' << "=========================================";
    std::cout << '\n' << "█████████████████████████████████████████";
    std::cout << '\n' << "█████████████████████████████████████████";
    std::cout << '\n' << "████████████████████████████████████████";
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
std::cout << "\nstopped the program\n";
std::cout << "Press Enter to close this terminal...\n";
std::cout.flush(); 

getchar();

system("kill -9 $PPID");
system("exit");
    return 0;
}
