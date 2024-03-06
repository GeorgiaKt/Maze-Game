#include <string>
#include <ncurses.h>
#include "Entity.h"

Entity::Entity() {} // default constructor that is called for objects of Potter, Malfoy

Entity::Entity(char plC, int col, int lines) // constructor that is called only for the gem
{
    playerC = plC; // initializing player's character - storing 'G' as player's Character for the gem
    init_pair(3, COLOR_BLUE, -1);
    attron(COLOR_PAIR(3));
    generateLocation(playerC, col, lines);
    attron(COLOR_PAIR(3));
}

Entity::~Entity() {}

void Entity::generateLocation(char playerC, int col, int lines) // generating and placing the enitities to a random location on the map
{
    while (true)
    {
        x = rand() % col;
        y = rand() % lines;
        if ((mvinch(y, x) & A_CHARTEXT) == ' ') // check if there is any wall or any other entity in this position
            mvaddch(y, x, playerC);             // setting player at the valid position found
        else
            continue;
        break;
    }
}

int Entity::getCurrentY()
{
    return y;
}

int Entity::getCurrentX()
{
    return x;
}

char Entity::getPlayerC()
{
    return playerC;
}