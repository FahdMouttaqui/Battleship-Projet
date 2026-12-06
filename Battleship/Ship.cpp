#include "Ship.h"
int Ship::i = 1;
Ship::Ship(string n, int s):id(i++), name(n), size(s)
{
	this->nbtouches = 0;
}

void Ship::gotShot()
{
	if (!isSunk())
		this->nbtouches++;
	else
		return;
}

bool Ship::isSunk() const{
	if (this->nbtouches == this->size)
		return true;
	else
		return false;
}

void Ship::displayInfo() const {
	cout <<"\n"<< this->name << endl;
	cout << "id: " << this->id << endl;
	cout << "Size: "<<this->size << endl;
	cout << "Got hit "<<this->nbtouches <<" times \n" << endl;
}

Ship::~Ship() {

}

