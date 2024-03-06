#ifndef ENTITY_h
#define ENTITY_h

#include "Engine.h"

class Entity
{
protected:
    int x, y;     // attributes used for positions x,y on the map - x for columns & y for lines
    char playerC; // character that every entinty in the game has a unique value
public:
    Entity();                              // default constructor - called for Potter & Malfoy
    Entity(char, int, int);                // constructor that is called only for the Gem
    virtual ~Entity();                     // destructor
    void generateLocation(char, int, int); // method that generates and places the enitities to a random location on the map
    // getters
    int getCurrentY();
    int getCurrentX();
    char getPlayerC();
};

#endif