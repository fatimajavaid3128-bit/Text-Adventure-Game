#ifndef GAMEFUNCTIONS_H
#define GAMEFUNCTIONS_H


#include "Player.h"
#include "Location.h"
#include <vector>
#include <string>

using namespace std;

//Inventory functions
bool hasItem(Player& cat, string item);
void removeItem(Player& cat, string item);
void showStatus(Player& cat);

//Cleanup
void cleanupWorld(vector<Location*>& world);

//Adventure Functions
void visitBeach(Player& cat, vector<Location*>& world);


void rescueParrot(Player& cat, vector<Location*>& world);
void exploreCabin(Player& cat, vector<Location*>& world);
void goForestPath(Player& cat, vector<Location*>& world);


void exploreRiver(Player& cat, vector<Location*>& world);
void goMountainsPath(Player& cat, vector<Location*>& world);


void meetMerchant(Player& cat, vector<Location*>& world);
void goVillagePath(Player& cat, vector<Location*>& world);


void meetTurtle(Player& cat, vector<Location*>& world);
void goParkPath(Player& cat, vector<Location*>& world);


void climbHill(Player& cat, vector<Location*>& world);


bool visitLighthouse(Player& cat, vector<Location*>& world);
bool openTreasureBox(Player& cat, vector<Location*>& world);


void enterHiddenDock(Player& cat, vector<Location*>& world);
bool boardShip(Player& cat, vector<Location*>& world);


void goHome(Player& cat, vector<Location*>& world);


#endif
