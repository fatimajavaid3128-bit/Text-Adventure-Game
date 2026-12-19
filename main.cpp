#include <iostream>
#include <ctime>
#include <vector>
#include <string>
#include "raylib.h"
#include "Player.h"
#include "Location.h"
#include "Gamefunction.h"
#include "Minigame.h"

using namespace std;

// ================================
// GLOBAL SCREEN VARIABLES
// ================================
int screen = 0;
string catName = "";
string passwordGuess = "";
int passwordTries = 0;
bool enteredLighthouse = false;
bool hasMap = false;
bool boardedShip = false;

// Turtle Minigame Variables (Screen 8)
int turtleSecret = 1;
int turtleAttempts = 3;
bool turtleDone = false;
string turtleMsg = "";

// ================================
// BUTTON FUNCTION
// ================================
bool DrawButton(Rectangle button, string text) {
    Vector2 mouse = GetMousePosition();
    bool hovering = CheckCollisionPointRec(mouse, button);
    if (hovering) {
        DrawRectangleRec(button, DARKGRAY);
    } else {
        DrawRectangleRec(button, GRAY);
    }
    DrawRectangleLinesEx(button, 2, WHITE);
    int textWidth = MeasureText(text.c_str(), 20);
    DrawText(text.c_str(), button.x + (button.width - textWidth) / 2, button.y + 15, 20, WHITE);
    return hovering && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// ========================================
// MAIN
// ========================================
int main() {
    InitWindow(1000, 700, "The Lost Cat Adventure");
    SetTargetFPS(60);
    srand(time(0));

    Player* cat = nullptr;
    vector<Location*> world;

    // ================================
    // CREATE 22 LOCATIONS
    // ================================
    world.push_back(new Location("1. Shipwreck", "A terrible storm destroys your ship. You wake up alone on an unknown island."));
    world.push_back(new Location("2. Ocean", "You look toward the ocean and notice something floating in the water."));
    world.push_back(new Location("3. Beach", "You arrive at a sandy beach."));
    world.push_back(new Location("4. Sandy Path", "Two signs stand in front of you. LEFT: Mountains. RIGHT: Forest."));
    world.push_back(new Location("5. Mountains", "You enter the mountains and discover a tall ladder."));
    world.push_back(new Location("6. Mountain Ladder", "You climb the ladder and reach the top of the mountain."));
    world.push_back(new Location("7. River", "You discover a river, a small boat, and a Golden Key."));
    world.push_back(new Location("8. Waterfall", "You follow the waterfall toward the main road."));
    world.push_back(new Location("9. Forest", "You enter a dark forest filled with tall trees."));
    world.push_back(new Location("10. Parrot", "A colorful parrot is trapped in some wires."));
    world.push_back(new Location("11. Cabin", "You discover an abandoned cabin with a mysterious cabinet."));
    world.push_back(new Location("12. Main Road", "The mountain and forest paths meet here."));
    world.push_back(new Location("13. Village", "You discover a small village."));
    world.push_back(new Location("14. Market", "A merchant is selling unusual items."));
    world.push_back(new Location("15. Park", "You enter a peaceful park."));
    world.push_back(new Location("16. Fountain", "There is a beautiful fountain and a turtle nearby."));
    world.push_back(new Location("17. Hill", "You climb a hill and see a lighthouse in the distance."));
    world.push_back(new Location("18. Lighthouse", "A mysterious lighthouse stands on the edge of the island."));
    world.push_back(new Location("19. Locked Box", "A mysterious box has a message: USE GOLD TO OPEN."));
    world.push_back(new Location("20. Hidden Dock", "You discover a secret dock hidden behind the island."));
    world.push_back(new Location("21. Pirate Ship", "A large pirate ship is waiting at the dock."));
    world.push_back(new Location("22. Home", "You have finally returned home."));

    // ========================================
    // GAME LOOP
    // ========================================
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(Color{30, 45, 65, 255});

        // Top HUD: Cat Name, Points, and Inventory
        if (cat != nullptr) {
            DrawText(("Cat: " + cat->name + "   Points: " + to_string(cat->points)).c_str(), 30, 20, 22, GOLD);

            string invText = "Inventory: ";
            for (int i = 0; i < cat->inventory.size(); i++) {
                invText += cat->inventory[i];
                if (i < cat->inventory.size() - 1) invText += ", ";
            }
            DrawText(invText.c_str(), 30, 50, 18, LIGHTGRAY);
        }

        // ========================================
        // SCREEN 0: WELCOME SCREEN
        // ========================================
        if (screen == 0) {
            DrawText("THE LOST CAT ADVENTURE", 220, 120, 40, WHITE);
            DrawText("What is your cat's name?", 350, 270, 25, WHITE);

            int key = GetCharPressed();
            while (key > 0) {
                if (key >= 32 && key <= 125 && catName.length() < 15) {
                    catName += (char)key;
                }
                key = GetCharPressed();
            }
            if (IsKeyPressed(KEY_BACKSPACE) && !catName.empty()) {
                catName.pop_back();
            }

            DrawRectangleLines(350, 320, 300, 45, WHITE);
            DrawText(catName.c_str(), 365, 332, 22, YELLOW);

            if (DrawButton({350, 430, 300, 55}, "START ADVENTURE")) {
                if (!catName.empty()) {
                    cat = new Player(catName);
                    screen = 1;
                }
            }
        }

        // ========================================
        // SCREEN 1: SHIPWRECK & OCEAN BOTTLE
        // ========================================
        else if (screen == 1) {
            DrawText(("Welcome, " + cat->name + "!").c_str(), 80, 110, 30, WHITE);
           // ASCII Art #1
           DrawText("/\\_/\\", 790, 75, 28, YELLOW);
           DrawText("( o.o )", 795, 102, 28, YELLOW);
           DrawText(" > ^ <", 800, 129, 28, YELLOW);
            DrawText(world[0]->description.c_str(), 80, 170, 22, LIGHTGRAY);
            DrawText(world[1]->description.c_str(), 80, 220, 22, LIGHTGRAY);
            DrawText("You find a bottle with a message inside:", 80, 280, 22, WHITE);
            DrawText("\"FIND THE LIGHTHOUSE IF YOU WANT TO BOARD OUR SHIP!\"", 80, 320, 22, YELLOW);

            if (DrawButton({350, 520, 300, 55}, "NEXT: GO TO BEACH")) {
                cat->addItem("Mysterious Bottle");
                visitBeach(*cat, world);
                screen = 2;
            }
        }

        // ========================================
        // SCREEN 2: BEACH & FIRST DECISION
        // ========================================
        else if (screen == 2) {
            DrawText(world[2]->name.c_str(), 80, 110, 30, WHITE);
            DrawText("You found a Food Bag on the beach! (+5 points)", 80, 170, 22, GREEN);
            DrawText(world[3]->name.c_str(), 80, 250, 28, WHITE);
            DrawText(world[3]->description.c_str(), 80, 300, 22, LIGHTGRAY);

            if (DrawButton({180, 500, 280, 55}, "LEFT: MOUNTAINS")) {
                goMountainsPath(*cat, world);
                screen = 3;
            }
            if (DrawButton({540, 500, 280, 55}, "RIGHT: FOREST")) {
                goForestPath(*cat, world);
                screen = 3;
            }
        }

        // ========================================
        // SCREEN 3: MAIN ROAD & SECOND DECISION
        // ========================================
        else if (screen == 3) {
            DrawText(world[11]->name.c_str(), 80, 110, 30, WHITE);
            DrawText("You found a Golden Key and a Gold Bag! (+25 points)", 80, 170, 22, GREEN);
            DrawText("You have reached the main road! Two paths lie ahead:", 80, 240, 22, LIGHTGRAY);
            DrawText("LEFT: Village    |    RIGHT: Park", 80, 290, 24, YELLOW);

            if (DrawButton({180, 500, 280, 55}, "LEFT: VILLAGE")) {
                goVillagePath(*cat, world);
                screen = 4;
            }
            if (DrawButton({540, 500, 280, 55}, "RIGHT: PARK")) {
                goParkPath(*cat, world);
                turtleSecret = rand() % 10 + 1;
                turtleAttempts = 3;
                turtleDone = false;
                turtleMsg = "TURTLE: Guess my lucky number between 1 and 10!";
                screen = 8;
            }
        }

        // ========================================
        // SCREEN 4: HILL & LIGHTHOUSE
        // ========================================
        else if (screen == 4) {
            DrawText(world[16]->name.c_str(), 80, 110, 30, WHITE);
            DrawText("You obtained the Lighthouse Key!", 80, 170, 22, GREEN);
            DrawText(world[16]->description.c_str(), 80, 230, 22, LIGHTGRAY);

            if (DrawButton({320, 500, 360, 55}, "CLIMB HILL & ENTER LIGHTHOUSE")) {
                climbHill(*cat, world);
                enteredLighthouse = visitLighthouse(*cat, world);
                if (enteredLighthouse) {
                    hasMap = openTreasureBox(*cat, world);
                }
                screen = 5;
            }
        }

        // ========================================
        // SCREEN 5: LOCKED BOX & HIDDEN DOCK
        // ========================================
        else if (screen == 5) {
            if (enteredLighthouse && hasMap) {
                DrawText(world[18]->name.c_str(), 80, 110, 30, WHITE);
                DrawText("You opened the box with your Golden Key!", 80, 170, 22, GREEN);
                DrawText("Inside you found a Secret Map and a Pirate Password:", 80, 220, 22, LIGHTGRAY);
                DrawText("PASSWORD: MOONLIGHT", 80, 270, 26, YELLOW);

                if (DrawButton({350, 500, 300, 55}, "GO TO HIDDEN DOCK")) {
                    enterHiddenDock(*cat, world);
                    screen = 6;
                }
            } else {
                DrawText("You cannot continue without opening the box.", 80, 200, 25, RED);
                if (DrawButton({350, 500, 300, 55}, "EXIT")) {
                    break;
}
}
}
// ========================================
// SCREEN 6: PIRATE SHIP PASSWORD
// ========================================
 else if (screen == 6) {
DrawText(world[20]->name.c_str(), 80, 110, 30, WHITE);
DrawText("PIRATE: Only those who know the password can enter!", 80, 170, 22, WHITE);
DrawText(("Enter password (Attempts left: " + to_string(3 - passwordTries) + "):").c_str(), 80, 230, 22, YELLOW);
int key = GetCharPressed();
while (key > 0) {
if (key >= 32 && key <= 125 && passwordGuess.length() < 15) {
passwordGuess += (char)key;
}
key = GetCharPressed();
}
if (IsKeyPressed(KEY_BACKSPACE) && !passwordGuess.empty()) {
passwordGuess.pop_back();
}
DrawRectangleLines(350, 300, 300, 45, WHITE);
DrawText(passwordGuess.c_str(), 365, 312, 22, YELLOW);
if (DrawButton({350, 420, 300, 55}, "BOARD SHIP")) {
if (passwordGuess == "MOONLIGHT" || passwordGuess == "moonlight") {
boardShip(*cat, world);
goHome(*cat, world);
boardedShip = true;
screen = 7;
} else {
passwordTries++;
passwordGuess = "";
if (passwordTries >= 3) {
boardedShip = false;
screen = 7;
}
}
}
}
// ========================================
        // SCREEN 7: ENDING SCREEN (HOME OR DOCK)
        // ========================================
        else if (screen == 7) {
            if (boardedShip) {
                DrawText("WELCOME HOME!", 320, 130, 40, GREEN);
                DrawText(world[21]->description.c_str(), 280, 210, 25, WHITE);
                DrawText(("Final Points: " + to_string(cat->points)).c_str(), 350, 270, 28, GOLD);
                // ASCII Art #2
                 DrawText("/\\_/\\", 455, 335, 28, YELLOW);
                 DrawText("( ^.^ )", 470, 370, 28, YELLOW);
                 DrawText(" > ^ <", 470, 400, 28, YELLOW);
            } else {
                DrawText("GAME OVER", 360, 130, 40, RED);
                DrawText("The pirate refused to let you aboard.", 260, 210, 25, WHITE);
            }

            if (DrawButton({350, 500, 300, 55}, "FINISH")) {
                break;
            }
        }
// ========================================
// SCREEN 8: TURTLE GUESSING MINIGAME
// ========================================
else if (screen == 8) {
playGuessingGame(*cat, turtleSecret, turtleAttempts, turtleDone, turtleMsg, screen);
}
EndDrawing();
}
if (cat != nullptr) {
delete cat;
}
cleanupWorld(world);
CloseWindow();
return 0;
}