#include <iostream>
#include <cstdlib>
#include <vector>
#include <string>
#include "Player.h"
#include "Location.h"
using namespace std;

//Mini-game using rand() where the player has to guess a number from 1-10
void playGuessingGame() {
    int secretNumber = rand() % 10 + 1;
    int guess;


    cout << "Guess my number (1-10): ";
    cin >> guess;


    if (guess == secretNumber) {
        cout << "Correct! You won a clue!\n";
    }
    else {
        cout << "Wrong! Try again.\n";
    }
}

//Frees all 20 heap allocated location objects using delete to prevent any memory leaks
void cleanupWorld(vector<Location*>& world){
    for (int i = 0; i < 20; i++){
        delete world[i];

    }
    world.clear();
}

//Left Branch from Sandy Path: visits Mountains, Mountain Cave, and River
void goMountainsPath(vector<Location*>& world){
    world[4]->displayLocation();
    world[5]->displayLocation();
    world[6]->displayLocation();
}

//Right Branch from Sandy Path: visits Forest and Forest Trail
void goForestPath(vector<Location*>& world){
    world[7]->displayLocation();
    world[8]->displayLocation();
}

//Left Branch from Crossroad: visits Market, GreenHouse, and Village
void goMarketPath(vector<Location*>& world){
    world[11]->displayLocation();
    world[12]->displayLocation();
    world[13]->displayLocation();

}

//Right Branch from Crossroad: visits Park, Park Path, and Hill
void goParkPath(vector<Location*>& world){
    world[14]->displayLocation();
    world[15]->displayLocation();
    world[16]->displayLocation();
}
int main() {

  // Ask for the cat's name and create the Player object
    string catName;
    cout << "What is your cat's name? ";
    cin >> catName;
    Player cat(catName);
    cout << "Welcome, " << cat.name << "!\n";
    /*
     /\_/\
    ( o.o )
     > ^ <


       /\
      /  \
     /____\
    |  __  |
    | |  | |
    | |__| |
    |______|


    WELCOME HOME! */

//Create all 20 Locations on the heap using 'new' and store the pointers in a vector

vector<Location*> world;

world.push_back(new Location("1.Shipwreck", ""));
world.push_back(new Location("2.Ocean", ""));
world.push_back(new Location("3.Beach", ""));
world.push_back(new Location("4.Sandy Path", "Go LEFT to Mountains or Right to Forest"));
world.push_back(new Location("5.Mountains", ""));
world.push_back(new Location("6.Mountain Cave", ""));
world.push_back(new Location("7.River", ""));
world.push_back(new Location("8.Forest ", ""));
world.push_back(new Location("9.Forest Trail", ""));
world.push_back(new Location("10.Road", "Go LEFT to Market or Right to Park"));
world.push_back(new Location("11.Crossroad", ""));
world.push_back(new Location("12.Market", ""));
world.push_back(new Location("13.GreenHouse", ""));
world.push_back(new Location("14.Village", ""));
world.push_back(new Location("15.Park ", ""));
world.push_back(new Location("16.Park Path", ""));
world.push_back(new Location("17.Hill", ""));
world.push_back(new Location("18.Harbor", ""));
world.push_back(new Location("19.Pirate Ship", ""));
world.push_back(new Location("20.Home", ""));


//Opening Sequence: Shipwreck -> Ocean -> Beach -> Sandy Path
world[0]->displayLocation();
world[1]->displayLocation();
world[2]->displayLocation();
world[3]->displayLocation();

//First Map Branch: Left (Mountains) or Right (Forest)
string choice;
cout << "Choose left/right" << endl;
cin >> choice;
 
if (choice == "left"){
    goMountainsPath(world);
}
else{
    goForestPath(world);
}

//Middle Checkpoints where paths meet back Road -> Crossroad
world[9]->displayLocation();
world[10]->displayLocation();

//Second Map Branch: Left (Market) or Right (Park)
cout << "Choose left/right" << endl;
cin >> choice;

if (choice == "left"){
    goMarketPath(world);
}
else{
    goParkPath(world);
}

//Final Sequence: Harbor -> Pirate Ship
world[17]->displayLocation();
world[18]->displayLocation();

//play the rand() number guessing game before boarding
playGuessingGame();

//Ship password check to board the pirate ship
 string password = "password can go here";
    string playerGuess;


    cout << "Enter the pirate ship password: ";
    cin >> playerGuess;


    if (playerGuess == password) {
        cout << "Correct! You can enter the ship!\n";
    }
    else {
        cout << "Wrong password!";
    }

    //Delete all allocated heap objects before exiting
    cleanupWorld(world);
    return 0;

}
