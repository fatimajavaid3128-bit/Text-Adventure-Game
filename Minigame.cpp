#include <cstdlib>
#include <string>
#include "raylib.h"
#include "Minigame.h"
#include "Gamefunction.h"

using namespace std;

      // Draws each number button (1-10) on the minigame screen
      bool DrawMinigameButton(Rectangle button, string text) {
         Vector2 mouse = GetMousePosition();
         bool hovering = CheckCollisionPointRec(mouse, button);


      if (hovering) {
        DrawRectangleRec(button, DARKGRAY);
    }
     
      else {
        DrawRectangleRec(button, GRAY);
    }

        DrawRectangleLinesEx(button, 2, WHITE);
        int textWidth = MeasureText(text.c_str(), 20);
        DrawText(text.c_str(), button.x + (button.width - textWidth) / 2, button.y + 15, 20, WHITE);
        return hovering && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

      // Turtle guessing game: player gets 3 tries to guess a number from 1 to 10
     void playGuessingGame(Player& cat, int& turtleSecret, int& turtleAttempts, bool& turtleDone, string& turtleMsg, int& screen) {
        DrawText("TURTLE GUESSING GAME", 270, 110, 32, GOLD);
        DrawText(turtleMsg.c_str(), 150, 170, 22, WHITE);

     if (!turtleDone) {
        DrawText(("Attempts left: " + to_string(turtleAttempts)).c_str(), 150, 220, 22, YELLOW);

        // Make 2 rows of 5 buttons for numbers 1-10
        for (int num = 1; num <= 10; num++) {
            int col = (num - 1) % 5;
            int row = (num - 1) / 5;
            Rectangle btn = { 210.0f + col * 120.0f, 290.0f + row * 85.0f, 95.0f, 55.0f };

            if (DrawMinigameButton(btn, to_string(num))) {
                if (num == turtleSecret) {
                    // Player guessed right -> give bonus points and Lighthouse Key
                    turtleDone = true;
                    cat.addPoints(10);
                    cat.addItem("Lighthouse Key");
                    cat.addPoints(10);
                    turtleMsg = "Correct! You won (+10 pts) and got the Lighthouse Key (+10 pts)!";
                } else {
                    turtleAttempts--;
                    if (turtleAttempts > 0) {
                        turtleMsg = "Wrong number! Try again.";
                    } else {
                        // Out of guesses -> take Gold Bag if they have it, still give the key
                        turtleDone = true;
                        if (hasItem(cat, "Gold Bag")) {
                            removeItem(cat, "Gold Bag");
                            cat.addPoints(-20);
                        }
                        cat.addItem("Lighthouse Key");
                        cat.addPoints(10);
                        turtleMsg = "Out of attempts! Lost Gold Bag (-20 pts), got Lighthouse Key (+10 pts).";
                    }
                }
            }
        }
    } 
    
                  else {
           // Done with the minigame, move on to the hill
                     if (DrawMinigameButton({350, 500, 300, 55}, "CONTINUE TO HILL")) {
                        screen = 4;
        }
    }
}