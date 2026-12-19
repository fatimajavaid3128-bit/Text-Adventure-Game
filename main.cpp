#include <iostream>
#include "raylib.h"
#include <ctime>
#include <vector>
#include <string>
#include "Player.h"
#include "Location.h"
#include "Gamefunction.h"
using namespace std;

int main() {


    // Start the random number generator
    srand(time(0));




    // Ask the player for the cat's name
    string catName;


    cout << "====================================\n";
    cout << "       THE LOST CAT ADVENTURE\n";
    cout << "====================================\n";


    cout << "\nWhat is your cat's name? ";


    cin >> catName;


    Player cat(catName);


    cout << "\nWelcome, " << cat.name << "!\n";




    // First ASCII art: Cat
    cout << "\n";
    cout << " /\\_/\\\\\n";
    cout << "( o.o )\n";
    cout << " > ^ <\n";




    // Create 22 locations on the heap using new
    // All location pointers are stored inside the world vector


    vector<Location*> world;




    // PART 1: Beginning locations


    world.push_back(new Location("1. Shipwreck",
        "A terrible storm destroys your ship. "
        "You wake up alone on an unknown island."));


    world.push_back(new Location("2. Ocean",
        "You look toward the ocean and notice something "
        "floating in the water."));


    world.push_back(new Location("3. Beach",
        "You arrive at a sandy beach."));


    world.push_back(new Location("4. Sandy Path",
        "Two signs stand in front of you. "
        "LEFT: Mountains. RIGHT: Forest."));




    // PART 2: Mountain and forest locations


    world.push_back(new Location("5. Mountains",
        "You enter the mountains and discover a tall ladder."));


    world.push_back(new Location("6. Mountain Ladder",
        "You climb the ladder and reach the top of the mountain."));


    world.push_back(new Location("7. River",
        "You discover a river, a small boat, and a Golden Key."));


    world.push_back(new Location("8. Waterfall",
        "You follow the waterfall toward the main road."));


    world.push_back(new Location("9. Forest",
        "You enter a dark forest filled with tall trees."));


    world.push_back(new Location("10. Parrot",
        "A colorful parrot is trapped in some wires."));


    world.push_back(new Location("11. Cabin",
        "You discover an abandoned cabin with a mysterious cabinet."));




    // PART 3: Second decision locations


    world.push_back(new Location("12. Main Road",
        "The mountain and forest paths meet here."));


    world.push_back(new Location("13. Village",
        "You discover a small village."));


    world.push_back(new Location("14. Market",
        "A merchant is selling unusual items."));


    world.push_back(new Location("15. Park",
        "You enter a peaceful park."));


    world.push_back(new Location("16. Fountain",
        "There is a beautiful fountain and a turtle nearby."));




    // PART 4: Final locations


    world.push_back(new Location("17. Hill",
        "You climb a hill and see a lighthouse in the distance."));


    world.push_back(new Location("18. Lighthouse",
        "A mysterious lighthouse stands on the edge of the island."));


    world.push_back(new Location("19. Locked Box",
        "A mysterious box has a message: USE GOLD TO OPEN."));


    world.push_back(new Location("20. Hidden Dock",
        "You discover a secret dock hidden behind the island."));


    world.push_back(new Location("21. Pirate Ship",
        "A large pirate ship is waiting at the dock."));


    world.push_back(new Location("22. Home",
        "You have finally returned home."));




    // =================================================
    // START OF THE GAME
    // =================================================


    cout << "\nThe adventure begins!\n";


    world[0]->displayLocation();




    // The cat discovers the mysterious bottle
    world[1]->displayLocation();


    cout << "\nYou see a mysterious bottle floating in the ocean.\n";


    cout << "You pick it up and discover a rolled paper inside.\n";


    cout << "The message says:\n";
    cout << "\"FIND THE LIGHTHOUSE IF YOU WANT TO BOARD OUR SHIP!\"\n";


    cat.addItem("Mysterious Bottle");




    // Visit the beach and collect the Food Bag
    visitBeach(cat, world);




    // =================================================
    // FIRST DECISION: MOUNTAINS OR FOREST
    // =================================================


    world[3]->displayLocation();


    string choice;


    cout << "\nChoose your path (left/right): ";


    cin >> choice;


    // Validate the player's choice
    while (choice != "left" && choice != "LEFT" &&
        choice != "right" && choice != "RIGHT") {


        cout << "Invalid choice! Enter left or right: ";
        cin >> choice;
    }


    if (choice == "left" || choice == "LEFT") {
        goMountainsPath(cat, world);
    }
    else {
        goForestPath(cat, world);
    }




    // Both first paths meet at the main road
    world[11]->displayLocation();


    cout << "\nYou have reached the main road!\n";




    // =================================================
    // SECOND DECISION: VILLAGE OR PARK
    // =================================================


    cout << "\nYou see two paths ahead.\n";


    cout << "LEFT: Village\n";
    cout << "RIGHT: Park\n";


    cout << "\nChoose your path (left/right): ";


    cin >> choice;


    while (choice != "left" && choice != "LEFT" &&
       choice != "right" && choice != "RIGHT") {


        cout << "Invalid choice! Enter left or right: ";
        cin >> choice;
    }


    if (choice == "left" || choice == "LEFT") {
        goVillagePath(cat, world);
    }
    else {
        goParkPath(cat, world);
    }




    // Both second paths meet at the hill
    climbHill(cat, world);




    // =================================================
    // LIGHTHOUSE AND LOCKED BOX
    // =================================================


    bool entered = visitLighthouse(cat, world);


    bool hasMap = false;


    if (entered) {


        hasMap = openTreasureBox(cat, world);
    }




    // =================================================
    // HIDDEN DOCK AND PIRATE SHIP
    // =================================================


    if (hasMap) {


        enterHiddenDock(cat, world);


        bool boarded = boardShip(cat, world);


        if (boarded) {


            goHome(cat, world);
        }


        else {


            cout << "\nYou could not board the pirate ship.\n";


            cout << "Your adventure ends at the hidden dock.\n";


            showStatus(cat);
        }
    }


    else {


        cout << "\nYou cannot continue without opening the box.\n";


        showStatus(cat);
    }




    // Delete all heap-allocated objects before exiting
    cleanupWorld(world);


    return 0;
}
