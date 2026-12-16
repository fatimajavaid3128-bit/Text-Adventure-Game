#ifndef Location_H
#define Location_H


#include <iostream>
#include <string>
using namespace std;

//Class representing each spot/room on the island map
class Location {
    public:
        string name; //Location Name
        string description; //Story text or description shown to the player
        bool visited;      //Tracks whether the player has been here yet
        bool itemAvailable; //True if there is an item to pick up there
        string itemName;    //Name of the item at this location

    //Constructor: Sets up a location
        Location(string locationName, string locationDescription, bool hasItem = false, string item = "") {
            name = locationName;
            description = locationDescription;
            visited = false;
            itemAvailable = hasItem;
            itemName = item;
        }

        //Prints the locations name, description, and any available item
        void displayLocation();
};


#endif
