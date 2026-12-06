#pragma once
#include <iostream>
#include <string>
#include "Board.h"
#include "Ship.h"
#include "Warrior.h"
#include "Destroyer.h"
#include "Tank.h"
using namespace std;
class Player
{
private:
	string name;
	Board B;
	Ship* ships[5];
	int score;
public:
	Player(string);
	void createFleet();
	void placeShips();
	bool attack(Player* O);
	void displayInfo() const;
	bool hasLost() const;
	~Player();

	
};

