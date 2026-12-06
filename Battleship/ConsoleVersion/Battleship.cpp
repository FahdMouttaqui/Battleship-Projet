// Original console version preserved as a backup.
// This file is intentionally not included in the graphical project's build.
#include <iostream>
#include <string>
#include "Board.h"
#include "Ship.h"
#include "Warrior.h"
#include "Destroyer.h"
#include "Tank.h"
#include "Player.h"
using namespace std;

int main()
{
    Player P1("Player 1");
    Player P2("Player 2");

    P1.createFleet();
    P2.createFleet();

    cout << "\n===== PLAYER 1 : PLACEMENT =====\n";
    P1.placeShips();

    cout << "\n===== PLAYER 2 : PLACEMENT =====\n";
    P2.placeShips();

    bool gameOver = false;

    while (!gameOver) {
        cout << "\n========== PLAYER 1 : ATTACK ==========\n";
        if (P1.attack(&P2)) {
            gameOver = true;
            break;
        }

        cout << "\n========== PLAYER 2 : ATTACK ==========\n";
        if (P2.attack(&P1)) {
            gameOver = true;
            break;
        }
    }

    cout << "\n========== GAME OVER ==========\n";
    return 0;
}
