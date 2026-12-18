#include "Player.h"


//constructor
Player::Player(string playerName) {
    name = playerName;
    points = 0;
    currentLocation = "shipwreck";
}


// Display points
void Player::showPoints() {
    cout << "Your total points: " << points << endl;
}


// Add points
void Player::addPoints(int amount) {
    points += amount;
}


// Display inventory
void Player::showInventory() {
     cout << "\n===== YOUR INVENTORY =====\n";


    if (inventory.empty()) {
        cout << "Your inventory is empty.\n";
    }
    else {
        for (int i = 0; i < inventory.size(); i++) {
            cout << i + 1 << ". "
                 << inventory[i] << endl;
        }
    }
}


// Add item to inventory
void Player::addItem(string item) {
    inventory.push_back(item);
}
