
#include <iostream>
#include <string>
#include <vector>


#include "gamefunction.h"
#include "minigame.h"


using namespace std;


// Checks whether the player has a specific item
bool hasItem(Player& cat, string item) {
    for (int i = 0; i < cat.inventory.size(); i++) {
        if (cat.inventory[i] == item) {
            return true;
        }
    }
    return false;
}


// Removes an item from the player's inventory
void removeItem(Player& cat, string item) {
    for (int i = 0; i < cat.inventory.size(); i++) {
        if (cat.inventory[i] == item) {
            cat.inventory.erase(cat.inventory.begin() + i);
            return;
        }
    }
}


// Allows the player to see their points and inventory
void showStatus(Player& cat) {
    cout << "\n========== PLAYER STATUS ==========\n";
    cat.showPoints();
    cat.showInventory();
    cout << "===================================\n";
}


// Deletes all heap-allocated location objects
void cleanupWorld(vector<Location*>& world) {
    for (int i = 0; i < world.size(); i++) {
        delete world[i];
    }
    world.clear();
}


// =====================================================
// PART 1: BEACH
// The cat finds a bag of food.
// =====================================================


void visitBeach(Player& cat, vector<Location*>& world) {


    world[2]->displayLocation();


    cout << "\nYou find a bag lying on the beach.\n";
    cout << "There is food inside!\n";
    cout << "You eat some food and keep the bag.\n";


    cat.addItem("Food Bag");
    cat.addPoints(5);


    cout << "+5 points!\n";
}


// =====================================================
// PART 2A: FOREST PATH
// The cat rescues a parrot and follows it to a cabin.
// =====================================================


void rescueParrot(Player& cat, vector<Location*>& world) {


    world[9]->displayLocation();


    cout << "\nYou see a colorful parrot trapped in wires.\n";
    cout << "You carefully help the parrot escape!\n";


    cat.addPoints(5);


    cout << "+5 points!\n";


    cout << "\nThe parrot notices your mysterious bottle.\n";
    cout << "It grabs the bottle and flies away!\n";


    cout << "You run after the parrot.\n";
}


// The cat explores the cabin and finds the Golden Key and Gold bag
void exploreCabin(Player& cat, vector<Location*>& world) {


    world[10]->displayLocation();


    cout << "\nYou enter the dark cabin.\n";
    cout << "Something shiny catches your attention.\n";


    cout << "You open a cabinet and discover a GOLDEN KEY and bag with gold inside!\n";


    cat.addItem("Golden Key");
    cat.addItem("Gold Bag");
    cat.addPoints(20);


    cout << "+5 points for exploring the cabin!\n";
    cout << "+15 points for finding the Golden Key and Gold Bag!\n";
}


// The complete forest branch
void goForestPath(Player& cat, vector<Location*>& world) {


    cout << "\nYou choose the FOREST path!\n";


    world[8]->displayLocation();


    rescueParrot(cat, world);


    cout << "\nThe parrot flies toward a small cabin.\n";


    exploreCabin(cat, world);


    cout << "\nYou leave the cabin and follow a narrow path.\n";
    cout << "The path leads to the main road.\n";
}


// =====================================================
// PART 2B: MOUNTAIN PATH
// The cat climbs a ladder and explores a river.
// =====================================================


void exploreRiver(Player& cat, vector<Location*>& world) {


    world[6]->displayLocation();


    cout << "\nYou discover a small boat near the river.\n";
    cout << "You look around and discover a GOLDEN KEY and a bag with gold inside!\n";


    cat.addItem("Golden Key");
    cat.addItem("Gold Bag");
    cat.addPoints(15);


    cout << "+15 points for finding the Golden Key and Gold bag!\n";


    cout << "\nYou explore the river and the small boat.\n";


    cat.addPoints(5);


    cout << "+5 points for exploring the river!\n";


    world[7]->displayLocation();


    cout << "You follow the waterfall path toward the main road.\n";
}


// The complete mountain branch
void goMountainsPath(Player& cat, vector<Location*>& world) {


    cout << "\nYou choose the MOUNTAIN path!\n";


    world[4]->displayLocation();


    cout << "\nYou discover a ladder.\n";
    cout << "You climb up the ladder!\n";


    world[5]->displayLocation();


    cat.addPoints(5);


    cout << "+5 points for climbing the mountain!\n";


    exploreRiver(cat, world);
}


// =====================================================
// PART 3A: VILLAGE PATH
// The villager tells the cat about pirates.
// The merchant exchanges the Food Bag for a key.
// =====================================================


void meetMerchant(Player& cat, vector<Location*>& world) {


    world[12]->displayLocation();


    cout << "\nA villager approaches you.\n";


    cout << "VILLAGER: Long ago, pirates used a hidden dock "
         << "on this island.\n";


    cat.addPoints(5);


    cout << "+5 points for learning the pirate story!\n";


    world[13]->displayLocation();


    cout << "\nYou visit the village market.\n";


    cout << "A merchant notices your Gold Bag.\n";


    cout << "MERCHANT: I have something valuable!\n";
    cout << "I will exchange it for your bag.\n";


    if (hasItem(cat, "Gold Bag")) {


        removeItem(cat, "Gold Bag");


        cout << "\nYou exchange your Gold Bag!\n";
        cout << "The merchant gives you a LIGHTHOUSE KEY!\n";


        cat.addItem("Lighthouse Key");
        cat.addPoints(15);


        cout << "+5 points for the exchange!\n";
        cout << "+10 points for the Lighthouse Key!\n";
    }
    else {


        cout << "You do not have a bag to exchange.\n";
    }
}




// Complete village branch
void goVillagePath(Player& cat, vector<Location*>& world) {


    cout << "\nYou choose the VILLAGE path!\n";


    meetMerchant(cat, world);
}




// =====================================================
// PART 3B: PARK PATH
// The cat meets a turtle and plays a guessing game.
// =====================================================




// The cat meets the turtle at the park
void meetTurtle(Player& cat, vector<Location*>& world) {


    world[14]->displayLocation();


    world[15]->displayLocation();


    cout << "\nYou approach the fountain to drink water.\n";


    cat.addPoints(5);


    cout << "+5 points!\n";


    cout << "\nA turtle suddenly appears!\n";


    cout << "TURTLE: I will reward you if you play my game!\n";


    playGuessingGame(cat);
}




// Complete park branch
void goParkPath(Player& cat, vector<Location*>& world) {


    cout << "\nYou choose the PARK path!\n";


    meetTurtle(cat, world);
}


// =====================================================
// PART 4: HILL AND LIGHTHOUSE
// Both the village and park paths meet here.
// =====================================================


// The cat climbs the hill and sees the lighthouse
void climbHill(Player& cat, vector<Location*>& world) {


    world[16]->displayLocation();


    cout << "\nYou climb the hill.\n";
    cout << "From the top, you can finally see the lighthouse!\n";


    cat.addPoints(5);


    cout << "+5 points for climbing the hill!\n";
}




// The cat uses the Lighthouse Key to enter
bool visitLighthouse(Player& cat, vector<Location*>& world) {


    cout << "\nYou arrive at the lighthouse!\n";


    if (!hasItem(cat, "Lighthouse Key")) {


        cout << "The lighthouse door is locked!\n";
        cout << "You need the Lighthouse Key.\n";


        return false;
    }


    world[17]->displayLocation();


    cout << "\nYou use the Lighthouse Key to open the door.\n";


    cat.addPoints(10);


    cout << "+10 points for entering the lighthouse!\n";


    return true;
}




// =====================================================
// PART 5: LOCKED BOX
// The Golden Key opens the box.
// The cat discovers a map and password.
// =====================================================


bool openTreasureBox(Player& cat, vector<Location*>& world) {


    world[18]->displayLocation();


    cout << "\nYou discover a locked box.\n";


    cout << "A message on the box says:\n";
    cout << "\"USE THE GOLDEN KEY TO OPEN.\"\n";
    if (!hasItem(cat, "Golden Key")) {


        cout << "\nYou do not have the Golden Key!\n";
        cout << "You cannot open the box.\n";


        return false;
    }


    cout << "\nYou remember the Golden Key!\n";


    cout << "You use it to open the box.\n";


    cat.addPoints(10);


    cout << "+10 points for opening the box!\n";


    cout << "\nInside the box you discover:\n";


    cout << "1. A mysterious map.\n";
    cout << "2. A secret pirate password.\n";


    cout << "\nThe password written on the paper is:\n";
    cout << "MOONLIGHT\n";


    cat.addItem("Secret Map");
    cat.addItem("Pirate Password");


    return true;
}




// =====================================================
// PART 6: HIDDEN DOCK
// The cat follows the map to the pirate ship.
// =====================================================


void enterHiddenDock(Player& cat, vector<Location*>& world) {


    world[19]->displayLocation();


    cout << "\nYou follow the mysterious map.\n";


    cout << "After walking for a while, you discover "
         << "a hidden dock!\n";


    cat.addPoints(10);


    cout << "+5 points for following the map!\n";
    cout << "+5 points for discovering the dock!\n";
}




// =====================================================
// PART 7: PIRATE SHIP
// The pirate asks the cat for the password.
// =====================================================


bool boardShip(Player& cat, vector<Location*>& world) {


    world[20]->displayLocation();


    cout << "\nA pirate is guarding the ship entrance.\n";


    cout << "PIRATE: Only those who know the password "
         << "can enter!\n";




    if (!hasItem(cat, "Pirate Password")) {


        cout << "You do not know the password!\n";


        return false;
    }




    string password = "MOONLIGHT";
    string playerGuess;


    // Give the player three chances to enter the password
    for (int i = 1; i <= 3; i++) {


        cout << "\nEnter the pirate password: ";


        cin >> playerGuess;


        if (playerGuess == password) {


            cout << "\nCorrect password!\n";


            cout << "The pirate allows you onto the ship!\n";


            cat.addPoints(20);


            cout << "+10 points for entering the password!\n";
            cout << "+10 points for boarding the ship!\n";


            return true;
        }


        else {


            cout << "Wrong password! Try again.\n";
        }
    }


    cout << "\nThe pirate refuses to let you aboard.\n";


    return false;
}




// =====================================================
// PART 8: HOME
// The cat finally returns home!
// =====================================================


void goHome(Player& cat, vector<Location*>& world) {


    world[21]->displayLocation();


    cout << "\nThe pirate ship begins sailing home!\n";


    cout << "After a long journey, you finally arrive home!\n";


    cout << "Your family is so happy to see you!\n";


    cat.addPoints(10);


    cout << "+10 points for making it home!\n";




    // Second ASCII art
    cout << "\n";


    cout << " /\\_/\\\\\n";
    cout << "( o.o )\n";
    cout << " > ^ <\n";


    cout << "\n========== WELCOME HOME! ==========\n";


    // Display final score and inventory
    showStatus(cat);
}
