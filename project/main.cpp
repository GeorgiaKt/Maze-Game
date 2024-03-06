/*
KATARA GEORGIA

compile: g++ *.cpp -o proj -lncurses
run: ./proj map1.txt
    or ./proj map2.txt
    or ./proj map3.txt

NOTES:
- the map file needs to have as the last line of the map a newline character ('\n')
- terminal size needs to be at least 32x77 (Rows x Col) for map map2.txt to run properly
- terminal can not be resized based on the dimensions of the map & if terminal is resized map is not properly displayed

*/

#include <iostream>
#include <ncurses.h>
#include "Engine.h"

int main(int argc, char **argv)
{
    initscr();            // initializing ncurses
    noecho();             // disables echoing characters typed by the user with getch()
    raw();                // disables line buffering
    keypad(stdscr, TRUE); // keypad for use of arrow keys

    if (argc == 2)
    {
        Engine engine(argv[1]); // creating an object of class Engine, passing as a parameter the path of the map given
        engine.run();           // runs the game
    }
    else
        printw("Map Path was not given\nExiting...\n");

    getch();  // waiting for user input in order to restore the terminal after using ncurses
    endwin(); // restoring the terminal after using ncurses

    return 0;
}
