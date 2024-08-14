#include <iostream>
#include <fstream>
#include <string>
#include <ncurses.h>
#include <vector>
#include "Engine.h"
#include "Entity.h"
#include "Enemy.h"
#include "Player.h"

using namespace std;

Engine::Engine(string mapPath)
{
    srand(time(0)); // so that the entities to not start at the same position every time the program runs

    // setting values for Engine's attributes
    this->mapPath = mapPath;

    curs_set(0); // making the cursor invisible

    initColors();
    initMap(); // method that stores map in a vector and initializes attributes based on height and width of the map
}

Engine::~Engine() {}

void Engine::initColors() // method that initializes the colors in ncurses
{
    if (has_colors() == FALSE)
    {
        endwin();
        printf("Your terminal does not support color! Exiting...\n");
        exit(1);
    }

    use_default_colors(); // in order to have as background the default color of the terminal
    start_color();
}

void Engine::homeScreen()
{
    string menuChoices [3] = {"PLAY", "ABOUT", "EXIT"}; 
    int choice;
    int highlight = 0;
    int row, col;
    getmaxyx(stdscr, row, col);

    while(1)
    {
        for(int i=0; i<3; i++)
        {
            if(i == highlight)
                attron(A_REVERSE);
            mvprintw((row / 2) + i, (col - menuChoices[i].length()) / 2, "%s", menuChoices[i].c_str());
            attroff(A_REVERSE);
        }

        int choice = getch();
        switch(choice)
        {
            case KEY_UP:
                highlight --;
                if (highlight == -1)
                    highlight = 2;
                break;
            case KEY_DOWN:
                highlight ++;
                if (highlight == 3)
                    highlight = 0;
                break;
            default:
                break;
        }
        if(choice == 10)
            break;   
    }

    if (menuChoices[highlight] == menuChoices[0]) //play
    {
        clear();
    }
    else if( menuChoices[highlight] == menuChoices[1]) //about
    {
        // about screen
    }
    else
    {
        clear();
        exitScreen();
    }
    refresh();
}

void Engine::exitScreen()
{
    string exitChoices [2] = {"YES", "NO"}; 
    string exitMsg = "Would you like to exit?";
    int choice;
    int highlight = 0;
    int row, col;
    getmaxyx(stdscr, row, col);
    mvprintw((row / 2) - 1, (col - exitMsg.length()) / 2, "%s", exitMsg.c_str());

    while(1)
    {
        for(int i=0; i<2; i++)
        {
            if(i == highlight)
                attron(A_REVERSE);
            mvprintw((row / 2) + i, (col - exitChoices[i].length()) / 2, "%s", exitChoices[i].c_str());
            attroff(A_REVERSE);
        }

        int choice = getch();
        switch(choice)
        {
            case KEY_UP:
                highlight --;
                if (highlight == -1)
                    highlight = 1;
                break;
            case KEY_DOWN:
                highlight ++;
                if (highlight == 2)
                    highlight = 0;
                break;
            default:
                break;
        }
        if(choice == 10)
            break;   
    }

    if (exitChoices[highlight] == exitChoices[0]) //yes
    {
        endwin();
        exit(0);
    }
    else //no
    {
        clear();
        run();
    }
    refresh();
}

void Engine::resScreen(int code) // based on the code, the user gets the results of the game - if he won or lost
{
    if (code == 1)
    {
        int row, col;
        string winMsg = "YOU WON !";
        string continueMsg = "Press anything to go to Home Screen or Esc to exit...";
        getmaxyx(stdscr, row, col);
        // placing messages on the screen
        mvprintw(row / 2, (col - winMsg.length()) / 2, "%s", winMsg.c_str());
        mvprintw(row - 5, (col - continueMsg.length()) / 2, "%s", continueMsg.c_str());
        refresh();
        // getting user input
        char ch = getch();
        if (ch != 27) // if the user presses anything other than Esc, continues to the game
        {
            clear();
            run(); // runs the game from the beginning - redirecting user to homeScreen
        }
        else
        {
            clear();
            exitScreen();
        }
    }
    else if (code == 0)
    {
        int row, col;
        string lostMsg = "YOU LOST...";
        string continueMsg = "Press anything to go to Home Screen or Esc to exit...";
        getmaxyx(stdscr, row, col);
        // placing messages on the screen
        mvprintw(row / 2, (col - lostMsg.length()) / 2, "%s", lostMsg.c_str());
        mvprintw(row - 5, (col - continueMsg.length()) / 2, "%s", continueMsg.c_str());
        refresh();
        // getting user input
        char ch = getch();
        if (ch != 27) // if the user presses anything other than Esc, continues to the game
        {
            clear();
            run(); // runs the game from the beginning - redirecting user to homeScreen
        }
        else
        {
            clear();
            exitScreen();
        }
    }
}

void Engine::initMap()
{
    try
    {
        string line;
        ifstream mapFile(mapPath); // opening map

        if (mapFile.is_open()) // only if the file has been successfully opened
        {
            while (getline(mapFile, line))
                map.push_back(line); // storing map in vector map

            for (int i = 0; i < map.size(); i++) // replacing dots with spaces in the vector
            {
                for (int j = 0; j < map[0].length(); j++)
                {
                    char tmp = map[i][j];
                    if (map[i][j] == '.')
                        map[i][j] = ' ';
                }
            }

            mapFile.close(); // closing file
            refresh();
        }
        else // if the file has not been successfully opened
            throw -2;
    }
    catch (int e) // in case the file has not been opened
    {
        printw("Error opening file !\n");
        exit(1); // code for error
    }

    // initializing map's attributes - with size() I get the number of lines and with length() the number of columns (length of the string) of the map
    mapLines = map.size();
    mapColumns = map[0].length();
}

void Engine::printMap() // method that prints the map that is stored in vector map
{
    // for (int i = 0; i < map.size(); i++) // printing the map on the screen
    //     printw("%s\n", map[i].c_str());
    for (int i=0; i < mapLines; i++)
    {
        for (int j=0; j < mapColumns; j++)
        {
            // change character printed for the maze walls
            if(map[i][j] == '*')
                mvaddch(i, j, ACS_CKBOARD);
            else if (map[i][j] == ' ')
                mvaddch(i, j, ' ');
        }
    }
}

void Engine::run()
{
    homeScreen();
    printMap();

    // creating entities
    Enemy enemy(mapColumns, mapLines);
    Player player(mapColumns, mapLines);
    Entity gem('G', mapColumns, mapLines);

    bool movP = false; // initializing local variable
    bool movE = false; // initializing local variable

    int ch = getch(); // getting user input
    if (ch != 27)     // if the user gives as input anything else other than Esc then moves the player through calling the method for player's movement
    {

        movP = player.move(ch, gem, this); // the player starts moving, move() returns true when the player reachs the goal/gem
        movE = enemy.move(gem, player);    // enemy also starts moving

        while (!movP && !movE) // movP==false
        {
            int ch = getch();
            if (ch != 27)
            {
                movP = player.move(ch, gem, this); // the player starts moving, move() returns true when the player reachs the goal/gem
                movE = enemy.move(gem, player);
            }
            else
            {
                attroff(COLOR_PAIR(3)); // setting off color of Gem's
                clear();
                exitScreen();
                endwin();
                exit(0);
            }
            refresh();
        }

        if (movP) // if mov is true then player reached the gem, he is the winner
        {
            clear();
            resScreen(1); // code 1 for winning
        }
        if (movE)
        {
            clear();
            resScreen(0); // code 0 for losing
        }
    }
    else // in case the map has been loaded on screen and user chooses to exit - redirects him on exitScreen
    {
        attroff(COLOR_PAIR(3)); // setting off color of Gem's
        clear();
        exitScreen();
        endwin();
        exit(0);
    }
}

// these getters should be called after initMap() is called, so that the vector map will be initialized !!
int Engine::getMapLines()
{
    return map.size();
}

int Engine::getMapColumns()
{
    return map[0].length();
}
