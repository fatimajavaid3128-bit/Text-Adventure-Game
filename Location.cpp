#include "Location.h"

void Location::displayLocation(){
    cout << "\n===========================================\n";
    cout << "LOCATION: " << name << endl;
    cout << "\n===========================================\n";
    cout << description << endl;

    visited = true;

    if (itemAvailable){
        cout << "[!] You spot an item here: " << itemName << endl;

    }
}