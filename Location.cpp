#include "Location.h"


// Constructor
Location::Location(string locationName, string locationDescription) {
    name = locationName;
    description = locationDescription;
    visited = false;
    itemAvailable = false;
    itemName = "";
}


//Displays the Location information
void Location::displayLocation() {
   cout << "\n===========================================\n";
   cout << "LOCATION: " << name << endl;
   cout << "\n===========================================\n";


   cout << description << endl;


   visited = true;


    if (itemAvailable){
        cout << "[!] You spot an item here: " << itemName << endl;
    }
}
