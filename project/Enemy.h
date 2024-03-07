#ifndef ENEMY_h
#define ENEMY_h
#include "Player.h"

class Enemy : public Entity
{
private:
    const short colorRed = 1; // code used for Red color
public:
    Enemy(int, int); // constructor
    ~Enemy();        // destructor
    bool move(Entity &, Player &);
};

#endif