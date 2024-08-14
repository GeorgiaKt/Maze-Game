#include <ncurses.h>
#include "Engine.h"
#include "Entity.h"
#include "Player.h"

Player::Player(int col, int lines)
{
    playerC = 'P';
    // initializing colors for Player
    init_pair(colorGreen, COLOR_GREEN, -1);
    attron(COLOR_PAIR(colorGreen));
    // placing Player on map
    generateLocation(playerC, col, lines);
}

Player::~Player() {}

bool Player::move(int c, Entity &g, Engine *e) // returns true if the player gets to the goal/gem
{
    int ch = c;
    attron(COLOR_PAIR(colorGreen)); // enable color for player/Player
    switch (ch)                     // checking cases for what the user gave as input
    {
    case KEY_UP:
    {
        chtype ch = mvinch(y - 1, x) & A_CHARTEXT;
        if (ch != (ACS_CKBOARD & A_CHARTEXT)) // check if there is any wall moving up
        {
            moves++;                                               // since the movement is valid, the counter is increased
            mvaddch(y, x, ' ');                                    // replace where the player was with space
            if ((mvinch(y - 1, x) & A_CHARTEXT) == g.getPlayerC()) // chechk if it got to the gem, moving up
            {
                attroff(COLOR_PAIR(colorGreen)); // disable color for player/Player
                return true;
            }
            y--;
            mvaddch(y, x, this->playerC); // move player to the new position (one up)
            hasMoved = true;              // since the movement is valid, the flag changes to true
        }
        break;
    }

    case KEY_DOWN:
    {
        chtype ch = mvinch(y + 1, x) & A_CHARTEXT;
        if (ch != (ACS_CKBOARD & A_CHARTEXT))
        // if ((mvinch(y + 1, x) & A_CHARTEXT) != '*')
        {
            moves++;
            mvaddch(y, x, ' ');
            if ((mvinch(y + 1, x) & A_CHARTEXT) == g.getPlayerC())
            {
                attroff(COLOR_PAIR(colorGreen));
                return true;
            }
            y++;
            mvaddch(y, x, this->playerC);
            hasMoved = true;
        }
        break;
    }

    case KEY_LEFT:
    {
        chtype ch = mvinch(y, x - 1) & A_CHARTEXT;
        if (ch != (ACS_CKBOARD & A_CHARTEXT))
        {
            moves++;
            mvaddch(y, x, ' ');
            if ((mvinch(y, x - 1) & A_CHARTEXT) == g.getPlayerC())
            {
                attroff(COLOR_PAIR(colorGreen));
                return true;
            }
            x--;
            mvaddch(y, x, this->playerC);
            hasMoved = true;
        }
        break;
    }

    case KEY_RIGHT:
    {
        chtype ch = mvinch(y, x + 1) & A_CHARTEXT;
        if (ch != (ACS_CKBOARD & A_CHARTEXT))
        {
            moves++;
            mvaddch(y, x, ' ');
            if ((mvinch(y, x + 1) & A_CHARTEXT) == g.getPlayerC())
            {
                attroff(COLOR_PAIR(colorGreen));
                return true;
            }
            x++;
            mvaddch(y, x, this->playerC);
            hasMoved = true;
        }
        break;
    }

    case 32:              // in case the user presses space - does nothing
        hasMoved = false; // using space means the player does not move
        break;

    case 27: // in case the user presses Esc - exits the program
        endwin();
        exit(0);
    }

    // the player has either moved or not and did not get to the gem

    if (hasMoved == true && (moves % 10) == 9) // finding a rand number every 10 moves when last move was valid (when arrow keys are pressed)
    {
        int tmp;
        tmp = rand() % 100; // gets number from 0 to 100
        if (tmp <= 8)       // changing Gem's location on map when rand() returns number<=8
        {
            attron(COLOR_PAIR(3));                                                    // enable color for gem
            mvaddch(g.getCurrentY(), g.getCurrentX(), ' ');                           // replace gem with space
            g.generateLocation(g.getPlayerC(), e->getMapColumns(), e->getMapLines()); // placing the gem in a new position
            attroff(COLOR_PAIR(3));                                                   // disable color for gem
        }
    }

    refresh();
    attroff(COLOR_PAIR(colorGreen));
    return false;
}
