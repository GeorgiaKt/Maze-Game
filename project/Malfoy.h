#ifndef MALFOY_h
#define MALFOY_h

class Malfoy : public Entity
{
private:
    const short colorGreen = 2;
    int moves = 0; // count the amount of moves the player has made
public:
    bool hasMoved = false;              // variable that gets true when the Malfoy/player has made a valid move
    Malfoy(int, int);                   // constructor
    ~Malfoy();                          // destructor
    bool move(int, Entity &, Engine *); // method responsible for object's movement
};

#endif