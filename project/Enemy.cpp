#include <ncurses.h>
#include "Entity.h"
#include "Enemy.h"
#include "Player.h"

Enemy::Enemy(int col, int lines)
{
    playerC = 'E'; // initializing player's character - attribute in Entity
    // initializing colors for Enemy
    init_pair(colorRed, COLOR_RED, -1);
    attron(COLOR_PAIR(1));
    // placing Enemy on map
    generateLocation(playerC, col, lines);
}

Enemy::~Enemy() {}

bool Enemy::move(Entity &g, Player &m) // method that returns true if Enemy gets to the gem
{
    attron(COLOR_PAIR(colorRed));
    if (x < g.getCurrentX()) // if Enemy is left of Player, Enemy moves right
    {
        if ((mvinch(y, x + 1) & A_CHARTEXT) != (ACS_CKBOARD & A_CHARTEXT)) // check if there is wall on the right
        {
            // checking current position
            if ((mvinch(y, x) & A_CHARTEXT) == m.getPlayerC()) // check if on the same position as Enemy is Player
            {
                mvaddch(y, x, m.getPlayerC()); // placing Player on that position
            }
            else
                mvaddch(y, x, ' '); // placing space on that position

            // checking next position
            if (((mvinch(y, x + 1) & A_CHARTEXT) == g.getPlayerC())) // check if on the right is gem
            {
                attroff(COLOR_PAIR(colorRed));
                return true;
            }
            // changing Player's position, one right
            x++;
            mvaddch(y, x, this->playerC);
        }
    }
    if (x < g.getCurrentX()) // if Enemy is right of Player, Enemy moves left
    {
        if ((mvinch(y, x - 1) & A_CHARTEXT) != (ACS_CKBOARD & A_CHARTEXT)) // check if there is wall on the left
        {
            // checking current position
            if ((mvinch(y, x) & A_CHARTEXT) == m.getPlayerC()) // check if on the same position as Enemy is Player
            {
                mvaddch(y, x, m.getPlayerC()); // placing Player on that position
            }
            else
                mvaddch(y, x, ' '); // placing space on that position

            // checking next position
            if (((mvinch(y, x - 1) & A_CHARTEXT) == g.getPlayerC())) // check if on the left is gem
            {
                attroff(COLOR_PAIR(colorRed));
                return true;
            }
            // changing Enemy's position, one left
            x--;
            mvaddch(y, x, this->playerC);
        }
    }
    if (y > g.getCurrentY()) // if Enemy is below Player, Enemy moves up
    {
        if ((mvinch(y - 1, x) & A_CHARTEXT) != (ACS_CKBOARD & A_CHARTEXT)) // check if there is wall above
        {
            // checking current position
            if ((mvinch(y, x) & A_CHARTEXT) == m.getPlayerC()) // check if on the same position as Enemy is Player
            {
                mvaddch(y, x, m.getPlayerC()); // placing Player on that position
            }
            else
                mvaddch(y, x, ' '); // placing space on that position

            // checking next position
            if ((mvinch(y - 1, x) & A_CHARTEXT) == g.getPlayerC()) // chechk if above is gem
            {
                attroff(COLOR_PAIR(colorRed));
                return true;
            }
            // changing Enemy's position, one up
            y--;
            mvaddch(y, x, this->playerC);
        }
    }
    if (y < g.getCurrentY()) // if Enemy is above Player, Enemy moves down
    {
        if ((mvinch(y + 1, x) & A_CHARTEXT) != (ACS_CKBOARD & A_CHARTEXT)) // check if there is wall below
        {
            // checking current position
            if ((mvinch(y, x) & A_CHARTEXT) == m.getPlayerC()) // check if on the same position as Enemy is Player
            {
                mvaddch(y, x, m.getPlayerC()); // placing Player on that position
            }
            else
                mvaddch(y, x, ' '); // placing space on that position

            // checking next position
            if ((mvinch(y + 1, x) & A_CHARTEXT) == g.getPlayerC()) // chechk if above is gem
            {
                attroff(COLOR_PAIR(colorRed));
                return true;
            }
            // changing Enemy's position, one down
            y++;
            mvaddch(y, x, this->playerC);
        }
    }

    refresh();

    attroff(COLOR_PAIR(colorRed));

    return false;
}
