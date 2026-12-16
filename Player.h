#ifndef PLAYER_H
#define PLAYER_H


#include <iostream>
#include <string>
#include <vector>
using namespace std;






class Player {
    public:
        string name;
        int points;
        string currentLocation;
        vector<string> inventory;


        Player(string playerName);


        void showInventory();
        void addItem(string item);
        void showPoints();
        void addPoints(int points);
};


#endif
