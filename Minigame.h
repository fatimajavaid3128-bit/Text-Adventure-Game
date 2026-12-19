#ifndef MINIGAME_H
#define MINIGAME_H

#include <string>
#include "Player.h"

using namespace std;

void playGuessingGame(Player& cat, int& turtleSecret, int& turtleAttempts, bool& turtleDone, string& turtleMsg, int& screen);

#endif
