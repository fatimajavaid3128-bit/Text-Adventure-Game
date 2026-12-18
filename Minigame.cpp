#include <iostream>
#include <cstdlib>
#include "minigame.h"
#include "gamefunction.h"


using namespace std;


void playGuessingGame(Player& cat) {


    int secretNumber = rand() % 10 + 1;
    int guess;
    bool won = false;


    cout << "\n===== TURTLE GUESSING GAME =====\n";
    cout << "Guess my lucky number!\n";
    cout << "Choose a number between 1 and 10.\n";
    cout << "You have 3 attempts.\n";


    for (int i = 1; i <= 3; i++) {


        cout << "\nAttempt " << i << ": ";
        cin >> guess;


        if (guess == secretNumber) {
            cout << "Correct! You won!\n";
            won = true;
            break;
        }
        else {
            cout << "Wrong number! Try again.\n";
        }
    }


    if (won) {
        cout << "\nTURTLE: Congratulations!\n";
        cat.addPoints(10);
        cout << "+10 points!\n";
    }
    else {
        cout << "\nTURTLE: You lost my game!\n";
        cout << "Give me your Gold Bag as payment!\n";


        if (hasItem(cat, "Gold Bag")) {
            removeItem(cat, "Gold Bag");
            cat.addPoints(-20);
            cout << "You gave the turtle your Gold Bag.\n";
            cout << "-20 points!\n";
        }
    }


    cout << "\nTURTLE: Here is your Lighthouse Key!\n";
    cat.addItem("Lighthouse Key");
    cat.addPoints(10);


    cout << "+10 points for the Lighthouse Key!\n";
    cout << "===== GAME OVER =====\n";
}
