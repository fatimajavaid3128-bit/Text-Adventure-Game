#ifndef Location_H
#define Location_H


#include <iostream>
#include <string>
using namespace std;


class Location {
    public:
        string name;
        string description;
        bool visited;
        bool itemAvailable;
        string itemName;


        Location(string locationName, string locationDescription, bool hasItem = false, string item = "") {
            name = locationName;
            description = locationDescription;
            visited = false;
            itemAvailable = hasItem;
            itemName = item;
        }


        void displayLocation();
};


#endif
