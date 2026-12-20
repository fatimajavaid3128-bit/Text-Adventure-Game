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
bool exitGame = false;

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
    while (!WindowShouldClose() && !exitGame) {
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
        // SCREEN 1: 1. SHIPWRECK & 2. OCEAN
        // ========================================
        else if (screen == 1) {
            DrawText(("Welcome, " + cat->name + "!").c_str(), 80, 110, 30, WHITE);
            // ASCII Art #1
            DrawText("/\\_/\\", 820, 75, 28, YELLOW);
            DrawText("( o.o )", 825, 102, 28, YELLOW);
            DrawText("> ^ <", 845, 129, 28, YELLOW);

            DrawText(world[0]->name.c_str(), 80, 160, 24, GOLD);
            DrawText(world[0]->description.c_str(), 80, 190, 21, LIGHTGRAY);
            DrawText(world[1]->name.c_str(), 80, 240, 24, GOLD);
            DrawText(world[1]->description.c_str(), 80, 270, 21, LIGHTGRAY);
            DrawText("Inside a floating bottle, a note reads:", 80, 320, 21, WHITE);
            DrawText("\"FIND THE LIGHTHOUSE IF YOU WANT TO BOARD OUR SHIP!\"", 80, 350, 21, YELLOW);

            if (DrawButton({350, 520, 300, 55}, "NEXT: GO TO BEACH")) {
                cat->addItem("Mysterious Bottle");
                visitBeach(*cat, world);
                screen = 2;
            }
        }

        // ========================================
        // SCREEN 2: 3. BEACH & 4. SANDY PATH
        // ========================================
        else if (screen == 2) {
            DrawText(world[2]->name.c_str(), 80, 110, 28, GOLD);
            DrawText(world[2]->description.c_str(), 80, 145, 22, LIGHTGRAY);
            DrawText("You found a Food Bag on the beach! (+5 points)", 80, 180, 22, GREEN);

            DrawText(world[3]->name.c_str(), 80, 250, 28, GOLD);
            DrawText(world[3]->description.c_str(), 80, 285, 22, LIGHTGRAY);

            if (DrawButton({180, 500, 280, 55}, "LEFT: MOUNTAINS")) {
                goMountainsPath(*cat, world);
                screen = 9;
            }
            if (DrawButton({540, 500, 280, 55}, "RIGHT: FOREST")) {
                goForestPath(*cat, world);
                screen = 11;
            }
        }

        // ========================================
        // SCREEN 9: 5. MOUNTAINS & 6. MOUNTAIN LADDER
        // ========================================
        else if (screen == 9) {
            DrawText(world[4]->name.c_str(), 80, 110, 28, GOLD);
            DrawText(world[4]->description.c_str(), 80, 145, 22, LIGHTGRAY);

            DrawText(world[5]->name.c_str(), 80, 230, 28, GOLD);
            DrawText(world[5]->description.c_str(), 80, 265, 22, LIGHTGRAY);
            DrawText("+5 points for climbing the mountain!", 80, 305, 22, GREEN);

            if (DrawButton({340, 500, 320, 55}, "NEXT: EXPLORE RIVER")) {
                screen = 10;
            }
        }

        // ========================================
        // SCREEN 10: 7. RIVER & 8. WATERFALL
        // ========================================
        else if (screen == 10) {
            DrawText(world[6]->name.c_str(), 80, 110, 28, GOLD);
            DrawText(world[6]->description.c_str(), 80, 145, 22, LIGHTGRAY);
            DrawText("You found a Golden Key and a Gold Bag! (+20 points)", 80, 185, 22, GREEN);

            DrawText(world[7]->name.c_str(), 80, 260, 28, GOLD);
            DrawText(world[7]->description.c_str(), 80, 295, 22, LIGHTGRAY);

            if (DrawButton({340, 500, 320, 55}, "NEXT: MAIN ROAD")) {
                screen = 3;
            }
        }

        // ========================================
        // SCREEN 11: 9. FOREST & 10. PARROT
        // ========================================
        else if (screen == 11) {
            DrawText(world[8]->name.c_str(), 80, 110, 28, GOLD);
            DrawText(world[8]->description.c_str(), 80, 145, 22, LIGHTGRAY);

            DrawText(world[9]->name.c_str(), 80, 230, 28, GOLD);
            DrawText(world[9]->description.c_str(), 80, 265, 22, LIGHTGRAY);
            DrawText("You freed the parrot (+5 pts)! It flies toward a cabin.", 80, 305, 22, GREEN);

            if (DrawButton({340, 500, 320, 55}, "NEXT: FOLLOW TO CABIN")) {
                screen = 12;
            }
        }

        // ========================================
        // SCREEN 12: 11. CABIN
        // ========================================
        else if (screen == 12) {
            DrawText(world[10]->name.c_str(), 80, 110, 28, GOLD);
DrawText(world[10]->description.c_str(), 80, 145, 22, LIGHTGRAY);
DrawText("Inside the cabinet, you find a Golden Key and a Gold Bag! (+20 points)", 80, 195, 22, GREEN);
DrawText("You follow a narrow path out of the woods.", 80, 250, 22, WHITE);
if (DrawButton({340, 500, 320, 55}, "NEXT: MAIN ROAD")) {
screen = 3;
}
}
// ========================================
// SCREEN 3: 12. MAIN ROAD & SECOND DECISION
// ========================================
else if (screen == 3) {
DrawText(world[11]->name.c_str(), 80, 110, 30, GOLD);
DrawText(world[11]->description.c_str(), 80, 150, 22, LIGHTGRAY);
DrawText("Two paths lie ahead:", 80, 220, 22, WHITE);
DrawText("LEFT: Village    |    RIGHT: Park", 80, 265, 24, YELLOW);
if (DrawButton({180, 500, 280, 55}, "LEFT: VILLAGE")) {
goVillagePath(*cat, world);
screen = 13;
}
if (DrawButton({540, 500, 280, 55}, "RIGHT: PARK")) {
goParkPath(*cat, world);
screen = 14;
}
}
// ========================================
// SCREEN 13: 13. VILLAGE & 14. MARKET
// ========================================
else if (screen == 13) {
DrawText(world[12]->name.c_str(), 80, 110, 28, GOLD);
DrawText(world[12]->description.c_str(), 80, 145, 22, LIGHTGRAY);
DrawText("A villager tells you about a hidden pirate dock! (+5 points)", 80, 180, 22, GREEN);
DrawText(world[13]->name.c_str(), 80, 250, 28, GOLD);
DrawText(world[13]->description.c_str(), 80, 285, 22, LIGHTGRAY);
DrawText("You trade your Gold Bag for the LIGHTHOUSE KEY! (+15 points)", 80, 325, 22, GREEN);
if (DrawButton({340, 500, 320, 55}, "NEXT: CLIMB THE HILL")) {
climbHill(*cat, world);
screen = 4;
}
}
// ========================================
// SCREEN 14: 15. PARK & 16. FOUNTAIN
// ========================================
else if (screen == 14) {
DrawText(world[14]->name.c_str(), 80, 110, 28, GOLD);
DrawText(world[14]->description.c_str(), 80, 145, 22, LIGHTGRAY);
DrawText(world[15]->name.c_str(), 80, 230, 28, GOLD);
DrawText(world[15]->description.c_str(), 80, 265, 22, LIGHTGRAY);
DrawText("You drink from the fountain (+5 pts). The turtle challenges you!", 80, 305, 22, YELLOW);
if (DrawButton({320, 500, 360, 55}, "PLAY TURTLE GUESSING GAME")) {
turtleSecret = rand() % 10 + 1;
turtleAttempts = 3;
turtleDone = false;
turtleMsg = "TURTLE: Guess my lucky number between 1 and 10!";
screen = 8;
}
}
// ========================================
// SCREEN 8: TURTLE GUESSING MINIGAME
// ========================================
else if (screen == 8) {
playGuessingGame(*cat, turtleSecret, turtleAttempts, turtleDone, turtleMsg, screen);
}
// ========================================
// SCREEN 4: 17. HILL
// ========================================
else if (screen == 4) {
DrawText(world[16]->name.c_str(), 80, 110, 30, GOLD);
DrawText(world[16]->description.c_str(), 80, 155, 22, LIGHTGRAY);
DrawText("+5 points for climbing the hill!", 80, 200, 22, GREEN);
if (DrawButton({320, 500, 360, 55}, "NEXT: GO TO LIGHTHOUSE")) {
enteredLighthouse = visitLighthouse(*cat, world);
screen = 15;
}
}
// ========================================
// SCREEN 15: 18. LIGHTHOUSE
// ========================================
else if (screen == 15) {
DrawText(world[17]->name.c_str(), 80, 110, 30, GOLD);
DrawText(world[17]->description.c_str(), 80, 155, 22, LIGHTGRAY);
if (enteredLighthouse) {
DrawText("You unlocked the lighthouse door with your Lighthouse Key! (+10 pts)", 80, 210, 22, GREEN);
if (DrawButton({320, 500, 360, 55}, "NEXT: INSPECT LOCKED BOX")) {
hasMap = openTreasureBox(*cat, world);
screen = 5;
}
} else {
DrawText("The door is locked and you don't have the Lighthouse Key!", 80, 210, 22, RED);
if (DrawButton({350, 500, 300, 55}, "EXIT")) {
break;
}
}
}
// ========================================
// SCREEN 5: 19. LOCKED BOX
// ========================================
else if (screen == 5) {
DrawText(world[18]->name.c_str(), 80, 110, 30, GOLD);
DrawText(world[18]->description.c_str(), 80, 150, 22, LIGHTGRAY);
if (enteredLighthouse && hasMap) {
DrawText("You opened the box with your Golden Key! (+10 points)", 80, 200, 22, GREEN);
DrawText("Inside you found a Secret Map and a Pirate Password:", 80, 245, 22, WHITE);
DrawText("PASSWORD: MOONLIGHT", 80, 290, 26, YELLOW);
if (DrawButton({350, 500, 300, 55}, "NEXT: HIDDEN DOCK")) {
enterHiddenDock(*cat, world);
screen = 6;
}
} else {
DrawText("You cannot continue without opening the box.", 80, 220, 25, RED);
if (DrawButton({350, 500, 300, 55}, "EXIT")) {
break;
}
}
}
        // ========================================
        // SCREEN 6: 20. HIDDEN DOCK & 21. PIRATE SHIP
        // ========================================
        else if (screen == 6) {
            DrawText(world[19]->name.c_str(), 80, 100, 24, GOLD);
            DrawText(world[19]->description.c_str(), 80, 130, 20, LIGHTGRAY);

            DrawText(world[20]->name.c_str(), 80, 175, 24, GOLD);
            DrawText("PIRATE: Only those who know the password can enter!", 80, 210, 21, WHITE);
            DrawText(("Enter password (Attempts left: " + to_string(3 - passwordTries) + "):").c_str(), 80, 250, 21, YELLOW);

            if (passwordTries > 0) {
                DrawText("Wrong password! Try again.", 365, 365, 20, RED);
            }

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

            DrawRectangleLines(350, 305, 300, 45, WHITE);
            DrawText(passwordGuess.c_str(), 365, 317, 22, YELLOW);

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
       // SCREEN 7: 22. HOME (ENDING SCREEN)
       // ========================================
        else if (screen == 7) {
            if (boardedShip) {
                DrawText("WELCOME HOME!", 320, 120, 40, GREEN);
                DrawText(world[21]->name.c_str(), 420, 175, 24, GOLD);
                DrawText(world[21]->description.c_str(), 280, 215, 25, WHITE);
                DrawText(("Final Points: " + to_string(cat->points)).c_str(), 350, 270, 28, GOLD);

                // ASCII Art #2: House
                DrawText("/\\", 485, 315, 26, YELLOW);
                DrawText("/  \\", 478, 340, 26, YELLOW);
                DrawText("/____\\", 462, 365, 26, YELLOW);
                DrawText("| [] |", 490, 390, 26, YELLOW);
            }  else {
                DrawText("GAME OVER", 360, 140, 40, RED);
                DrawText("Wrong password! The pirate refused to let you aboard.", 180, 215, 24, WHITE);
                DrawText(("Final Points: " + to_string(cat->points)).c_str(), 350, 270, 28, GOLD);

                // ASCII Art #3: Sad Cat
                DrawText("/\\_/\\", 450, 330, 28, SKYBLUE);
                DrawText("( T.T )", 455, 360, 28, SKYBLUE);
                DrawText("> ^ <", 475, 390, 28, SKYBLUE);
            }
            if (DrawButton({350, 500, 300, 55}, "FINISH")) {
                exitGame = true;
            }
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