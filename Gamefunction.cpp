
#include <iostream>
#include <string>
#include <vector>
#include "Gamefunction.h"
#include "Minigame.h"

using namespace std;

// =========================================
// INVENTORY FUNCTIONS
// =========================================
bool hasItem(Player& cat, string item) {
    for (int i = 0; i < cat.inventory.size(); i++) {
        if (cat.inventory[i] == item) {
            return true;
        }
    }
    return false;
}

void removeItem(Player& cat, string item) {
    for (int i = 0; i < cat.inventory.size(); i++) {
        if (cat.inventory[i] == item) {
            cat.inventory.erase(cat.inventory.begin() + i);
            return;
        }
    }
}

void showStatus(Player& cat) {
    cat.showPoints();
    cat.showInventory();
}

// =========================================
// CLEANUP
// =========================================
void cleanupWorld(vector<Location*>& world) {
    for (int i = 0; i < world.size(); i++) {
        delete world[i];
    }
    world.clear();
}

// =====================================================
// PART 1: BEACH
// =====================================================
void visitBeach(Player& cat, vector<Location*>& world) {
    world[2]->displayLocation();
    cat.addItem("Food Bag");
    cat.addPoints(5);
}

// =====================================================
// PART 2A: FOREST PATH
// =====================================================
void rescueParrot(Player& cat, vector<Location*>& world) {
    world[9]->displayLocation();
    cat.addPoints(5);
}

void exploreCabin(Player& cat, vector<Location*>& world) {
    world[10]->displayLocation();
    cat.addItem("Golden Key");
    cat.addItem("Gold Bag");
    cat.addPoints(20);
}

void goForestPath(Player& cat, vector<Location*>& world) {
    world[8]->displayLocation();
    rescueParrot(cat, world);
    exploreCabin(cat, world);
}

// =====================================================
// PART 2B: MOUNTAIN PATH
// =====================================================
void exploreRiver(Player& cat, vector<Location*>& world) {
    world[6]->displayLocation();
    cat.addItem("Golden Key");
    cat.addItem("Gold Bag");
    cat.addPoints(15);
    cat.addPoints(5);
    world[7]->displayLocation();
}

void goMountainsPath(Player& cat, vector<Location*>& world) {
    world[4]->displayLocation();
    world[5]->displayLocation();
    cat.addPoints(5);
    exploreRiver(cat, world);
}

// =====================================================
// PART 3A: VILLAGE PATH
// =====================================================
void meetMerchant(Player& cat, vector<Location*>& world) {
    world[12]->displayLocation();
    cat.addPoints(5);
    world[13]->displayLocation();

    if (hasItem(cat, "Gold Bag")) {
        removeItem(cat, "Gold Bag");
        cat.addItem("Lighthouse Key");
        cat.addPoints(15);
    }
}

void goVillagePath(Player& cat, vector<Location*>& world) {
    meetMerchant(cat, world);
}

// =====================================================
// PART 3B: PARK PATH
// =====================================================
void meetTurtle(Player& cat, vector<Location*>& world) {
    world[14]->displayLocation();
    world[15]->displayLocation();
    cat.addPoints(5);
}

void goParkPath(Player& cat, vector<Location*>& world) {
    meetTurtle(cat, world);
}

// =====================================================
// PART 4: HILL AND LIGHTHOUSE
// =====================================================
void climbHill(Player& cat, vector<Location*>& world) {
    world[16]->displayLocation();
    cat.addPoints(5);
}

bool visitLighthouse(Player& cat, vector<Location*>& world) {
    if (!hasItem(cat, "Lighthouse Key")) {
        return false;
    }
    world[17]->displayLocation();
    cat.addPoints(10);
    return true;
}

// =====================================================
// PART 5: LOCKED BOX
// =====================================================
bool openTreasureBox(Player& cat, vector<Location*>& world) {
    world[18]->displayLocation();
    if (!hasItem(cat, "Golden Key")) {
        return false;
    }
    cat.addPoints(10);
    cat.addItem("Secret Map");
    cat.addItem("Pirate Password");
    return true;
}

// =====================================================
// PART 6: HIDDEN DOCK
// =====================================================
void enterHiddenDock(Player& cat, vector<Location*>& world) {
    world[19]->displayLocation();
    cat.addPoints(10);
}

// =====================================================
// PART 7: PIRATE SHIP
// =====================================================
bool boardShip(Player& cat, vector<Location*>& world) {
    world[20]->displayLocation();
    if (!hasItem(cat, "Pirate Password")) {
        return false;
    }
    cat.addPoints(20);
    return true;
}

// =====================================================
// PART 8: HOME
// =====================================================
void goHome(Player& cat, vector<Location*>& world) {
    world[21]->displayLocation();
    cat.addPoints(10);
    showStatus(cat);
}