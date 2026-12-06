#include "Player.h"

Player::Player(string n)
{
	this->name = n;
	this->score = 0;
	for (int i = 0;i < 5;i++) {
		this->ships[i] = nullptr;
	}
}

void Player::createFleet()
{
	this->ships[0] = new Warrior();
	this->ships[1] = new Warrior();
	this->ships[2] = new Destroyer();
	this->ships[3] = new Destroyer();
	this->ships[4] = new Tank();
}

void Player::placeShips() {
	int tl, tc;
	char th;
	bool placed;
	for (int i = 0;i < 5;i++) {
		do {
			cout << "Place your Ship N" << i << endl;
			this->ships[i]->displayInfo();
			do {
				cout << "Row: ";
				cin >> tl;
				if (tl < 0 || tl > 9)
					cout << "Invalid Row, Try again!" << endl;
			} while (tl < 0 || tl > 9);

			do {
				cout << endl << "Column: ";
				cin >> tc;
				if (tc < 0 || tc > 9)
					cout << "Invalid Column, Try again!" << endl;
			} while(tc < 0 || tc > 9);
			do {
				cout << "Orientation (H/V): ";
				cin >> th;
				if (th != 'H' && th != 'h' && th != 'V' && th != 'v')
					cout << "Invalid Orientation pls try again!" << endl;
			} while (th != 'H' && th != 'h' && th != 'V' && th != 'v');
			cout << "\n";
			placed = this->B.placeShip(this->ships[i], tl, tc, th);
			if(!placed){
				cout << "Placement Failed! Try again!" << endl;
			}
		}while (!placed);
	}
}

bool Player::attack(Player* O)
{
	int tl, tc;
	do {
		cout << "Where you shoot your opponent?" << endl;
		do {
			cout << "Row: ";
			cin >> tl;
			if (tl < 0 || tl >9)
				cout << "Invalid Row, Try again!" << endl;
		} while (tl < 0 || tl > 9);

		do {
			cout << endl << "Column: ";
			cin >> tc;
			if (tc < 0 || tc > 9)
				cout << "Invalid Column, Try again!" << endl;
		} while (tc < 0 || tc > 9);
		if (!(O->B.isValid(tl, tc)))
			cout << "Please try again!" << endl;
	} while (!(O->B.isValid(tl, tc)));
	Ship* tmp;
	tmp=O->B.gotShot(tl, tc);
	if (tmp != nullptr){
		cout << "+" << tmp->calculatePoints() << " Points!" << endl;
		this->score += tmp->calculatePoints();
		this->displayInfo();
		if (O->hasLost()) {
			cout << "Congrats " << this->name << " You Won!" << endl;
			cout << "Score: " << this->score<<" Points!" << endl;
			return true;
		}
	}
	return false;
}

void Player::displayInfo() const
{
	cout << this->name << endl;
	cout << "Score: " << this->score << endl;
	
}

bool Player::hasLost() const
{
	return (this->B.allShipsSunk());
}

Player::~Player()
{
	for (int i = 0;i < 5;i++) {
		delete this->ships[i];
	}
}
