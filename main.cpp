#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <string>
#include "Player.h"
#include "Location.h"
using namespace std;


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

void cleanupWorld(vector<Location*>& world){
    for (int i = 0; i < 20; i++){
        delete world[i];

    }
    world.clear();
}

void goMountainsPath(vector<Location*>&){
    world[4]->displayLocation();
    world[5]->displayLocation();
    world[6]->displayLocation();
}

void goForestPath(vector<Location*>&){
    world[7]->displayLocation();
    world[8]->displayLocation();
}

void goMarketPath(vector<Location*>&){
    world[11]->displayLocation();
    world[12]->displayLocation();
    world[13]->displayLocation();

}

void goParkPath(vector<Location*>&){
    world[14]->displayLocation();
    world[15]->displayLocation();
    world[16]->displayLocation();
}
int main() {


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
Ship password 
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
    return 0;

}
