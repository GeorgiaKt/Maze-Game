#ifndef PLAYER_h
#define PLAYER_h

class Player : public Entity
{
private:
    const short colorGreen = 2;
    int moves = 0; // count the amount of moves the player has made
public:
    bool hasMoved = false;              // variable that gets true when the Player/player has made a valid move
    Player(int, int);                   // constructor
    ~Player();                          // destructor
    bool move(int, Entity &, Engine *); // method responsible for object's movement
};

#endif