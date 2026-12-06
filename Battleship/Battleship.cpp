// Battleship.cpp : Ce fichier contient la fonction 'main'. L'exécution du programme commence et se termine à cet endroit.
//

#include <iostream>
#include<string>
#include"Board.h"
#include"Ship.h"
#include"Warrior.h"
#include "Destroyer.h"
#include "Tank.h"
#include"Player.h"
using namespace std;
int main()
{
    Player P1("Player 1");
    Player P2("Player 2");

    // Creation des flottes
    P1.createFleet();
    P2.createFleet();

    // Placement des navires
    cout << "\n===== PLAYER 1 : PLACEMENT =====\n";
    P1.placeShips();

    cout << "\n===== PLAYER 2 : PLACEMENT =====\n";
    P2.placeShips();

    bool gameOver = false;

    while (!gameOver)
    {
        // Tour du joueur 1
        cout << "\n========== PLAYER 1 : ATTACK ==========\n";

        if (P1.attack(&P2))
        {
            gameOver = true;
            break;
        }

        // Tour du joueur 2
        cout << "\n========== PLAYER 2 : ATTACK ==========\n";

        if (P2.attack(&P1))
        {
            gameOver = true;
            break;
        }
    }

    cout << "\n========== GAME OVER ==========\n";

    return 0;
}