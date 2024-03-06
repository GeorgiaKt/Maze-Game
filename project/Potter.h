#ifndef POTTER_h
#define POTTER_h
#include "Malfoy.h"

class Potter : public Entity
{
private:
    const short colorRed = 1; // code used for Red color
public:
    Potter(int, int); // constructor
    ~Potter();        // destructor
    bool move(Entity &, Malfoy &);
};

#endif