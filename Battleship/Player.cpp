#include "Player.h"

Player::Player(string n)
{
    name = n;
    score = 0;

    for (int i = 0; i < 5; i++)
        ships[i] = nullptr;
}

void Player::createFleet()
{
    ships[0] = new Warrior();
    ships[1] = new Warrior();
    ships[2] = new Destroyer();
    ships[3] = new Destroyer();
    ships[4] = new Tank();
}

bool Player::placeShipAt(int shipIndex, int row, int column, char orientation)
{
    if (shipIndex < 0 || shipIndex >= 5 || ships[shipIndex] == nullptr)
        return false;

    return B.placeShip(ships[shipIndex], row, column, orientation);
}

int Player::boardCellAt(int row, int column) const
{
    return B.cellAt(row, column);
}

bool Player::isValidAttack(int row, int column) const
{
    return B.isValid(row, column);
}

Ship* Player::receiveAttack(int row, int column)
{
    return B.gotShot(row, column);
}

int Player::awardPoints(const Ship* sunkShip)
{
    if (sunkShip != nullptr)
        score += sunkShip->calculatePoints();

    return score;
}

void Player::placeShips()
{
    int row, column;
    char orientation;
    bool placed;

    for (int i = 0; i < 5; i++) {
        do {
            cout << "Place your ship number " << i + 1 << endl;
            ships[i]->displayInfo();

            do {
                cout << "Row: ";
                cin >> row;
            } while (row < 0 || row > 9);

            do {
                cout << "Column: ";
                cin >> column;
            } while (column < 0 || column > 9);

            do {
                cout << "Orientation (H/V): ";
                cin >> orientation;
            } while (orientation != 'H' && orientation != 'h' &&
                     orientation != 'V' && orientation != 'v');

            placed = B.placeShip(ships[i], row, column, orientation);
            if (!placed)
                cout << "Placement failed. Try again!" << endl;

        } while (!placed);
    }
}

bool Player::attack(Player* O)
{
    int row, column;

    do {
        cout << "Where do you shoot your opponent?" << endl;
        cout << "Row: ";
        cin >> row;
        cout << "Column: ";
        cin >> column;
    } while (!O->isValidAttack(row, column));

    Ship* sunkShip = O->receiveAttack(row, column);

    if (sunkShip != nullptr) {
        awardPoints(sunkShip);
        displayInfo();

        if (O->hasLost()) {
            cout << "Congrats " << name << ", you won!" << endl;
            cout << "Score: " << score << " points!" << endl;
            return true;
        }
    }

    return false;
}

void Player::displayInfo() const
{
    cout << name << endl;
    cout << "Score: " << score << endl;
}

bool Player::hasLost() const
{
    return B.allShipsSunk();
}

Player::~Player()
{
    for (int i = 0; i < 5; i++)
        delete ships[i];
}
