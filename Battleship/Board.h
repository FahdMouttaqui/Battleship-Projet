#pragma once
#include<iostream>
#include<string>
#include"Ship.h"
using namespace std;
class Board
{
private:
	int grid[10][10];
	int nbShips;
	Ship* ships[5];
public:
	Board();
	void afficher() const;
	bool placeShip(Ship*, int l, int c, char);
	bool checkEmpty(int size, int l, int c, char o);
	Ship* gotShot(int l, int c);
	bool allShipsSunk()const;
	void addShip(Ship*);
	bool isValid(int l, int c) const;
	~Board();
};

