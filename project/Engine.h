#ifndef ENGINE_H
#define ENGINE_H

#include <string>
#include <vector>

using namespace std;

class Engine
{
private:
    vector<string> map;
    string mapPath;
    int mapLines;
    int mapColumns;

    // private methods, any other class does not have access to these methods
    void initMap();    // method that stores map in a vector and initializes attributes based on height and width of the map
    void printMap();   // method that prints map on screen
    void initColors(); // method that initiaalizes the colors in ncurses

    void homeScreen();
    void aboutScreen();
    void exitScreen();
    void resScreen(int);

public:
    Engine(string); // constructor
    ~Engine();      // destructor
    // getters
    int getMapLines();   // returns mapLines
    int getMapColumns(); // returns mapColumns

    void run(); // runs the Game
};

#endif