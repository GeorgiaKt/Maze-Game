#include <ncurses.h>
#include "Entity.h"
#include "Potter.h"
#include "Malfoy.h"

Potter::Potter(int col, int lines)
{
    playerC = 'P'; // initializing player's character - attribute in Entity
    // initializing colors for Potter
    init_pair(colorRed, COLOR_RED, -1);
    attron(COLOR_PAIR(1));
    // placing Potter on map
    generateLocation(playerC, col, lines);
}

Potter::~Potter() {}

bool Potter::move(Entity &g, Malfoy &m) // method that returns true if Potter gets to the gem
{
    attron(COLOR_PAIR(colorRed));
    if (x < g.getCurrentX()) // if Potter is left of Malfoy, Potter moves right
    {
        if ((mvinch(y, x + 1) & A_CHARTEXT) != '*') // check if there is wall on the right
        {
            // checking current position
            if ((mvinch(y, x) & A_CHARTEXT) == m.getPlayerC()) // check if on the same position as Potter is Malfoy
            {
                mvaddch(y, x, m.getPlayerC()); // placing Malfoy on that position
            }
            else
                mvaddch(y, x, ' '); // placing space on that position

            // checking next position
            if (((mvinch(y, x + 1) & A_CHARTEXT) == g.getPlayerC())) // check if on the right is gem
            {
                attroff(COLOR_PAIR(colorRed));
                return true;
            }
            // changing Malfoy's position, one right
            x++;
            mvaddch(y, x, this->playerC);
        }
    }
    if (x < g.getCurrentX()) // if Potter is right of Malfoy, Potter moves left
    {
        if ((mvinch(y, x - 1) & A_CHARTEXT) != '*') // check if there is wall on the left
        {
            // checking current position
            if ((mvinch(y, x) & A_CHARTEXT) == m.getPlayerC()) // check if on the same position as Potter is Malfoy
            {
                mvaddch(y, x, m.getPlayerC()); // placing Malfoy on that position
            }
            else
                mvaddch(y, x, ' '); // placing space on that position

            // checking next position
            if (((mvinch(y, x - 1) & A_CHARTEXT) == g.getPlayerC())) // check if on the left is gem
            {
                attroff(COLOR_PAIR(colorRed));
                return true;
            }
            // changing Potter's position, one left
            x--;
            mvaddch(y, x, this->playerC);
        }
    }
    if (y > g.getCurrentY()) // if Potter is below Malfoy, Potter moves up
    {
        if ((mvinch(y - 1, x) & A_CHARTEXT) != '*') // check if there is wall above
        {
            // checking current position
            if ((mvinch(y, x) & A_CHARTEXT) == m.getPlayerC()) // check if on the same position as Potter is Malfoy
            {
                mvaddch(y, x, m.getPlayerC()); // placing Malfoy on that position
            }
            else
                mvaddch(y, x, ' '); // placing space on that position

            // checking next position
            if ((mvinch(y - 1, x) & A_CHARTEXT) == g.getPlayerC()) // chechk if above is gem
            {
                attroff(COLOR_PAIR(colorRed));
                return true;
            }
            // changing Potter's position, one up
            y--;
            mvaddch(y, x, this->playerC);
        }
    }
    if (y < g.getCurrentY()) // if Potter is above Malfoy, Potter moves down
    {
        if ((mvinch(y + 1, x) & A_CHARTEXT) != '*') // check if there is wall below
        {
            // checking current position
            if ((mvinch(y, x) & A_CHARTEXT) == m.getPlayerC()) // check if on the same position as Potter is Malfoy
            {
                mvaddch(y, x, m.getPlayerC()); // placing Malfoy on that position
            }
            else
                mvaddch(y, x, ' '); // placing space on that position

            // checking next position
            if ((mvinch(y + 1, x) & A_CHARTEXT) == g.getPlayerC()) // chechk if above is gem
            {
                attroff(COLOR_PAIR(colorRed));
                return true;
            }
            // changing Potter's position, one down
            y++;
            mvaddch(y, x, this->playerC);
        }
    }

    refresh();

    attroff(COLOR_PAIR(colorRed));

    return false;
}
