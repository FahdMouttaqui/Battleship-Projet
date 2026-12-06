#pragma once
#include<iostream>
#include<string>
using namespace std;
class Ship
{
private:
	
	static int i;
	int nbtouches;
	
public:
	Ship(string, int);
	const string name;
	const int id;
	const int size;
	virtual int calculatePoints()const = 0;
	void gotShot();
	bool isSunk() const;
	void displayInfo() const;
	virtual ~Ship();
};

