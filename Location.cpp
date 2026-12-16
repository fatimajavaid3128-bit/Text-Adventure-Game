#include "Location.h"

//Displays the Location details and marks it as visited
void Location::displayLocation(){
    cout << "\n===========================================\n";
    cout << "LOCATION: " << name << endl;
    cout << "\n===========================================\n";
    cout << description << endl;

    visited = true;

    //Alert the player if an item is waiting at this location
    if (itemAvailable){
        cout << "[!] You spot an item here: " << itemName << endl;

    }
}