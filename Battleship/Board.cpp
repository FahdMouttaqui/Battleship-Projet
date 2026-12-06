#include "Board.h"

Board::Board()
{
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            grid[i][j] = 0;
        }
    }

    nbShips = 0;

    for (int i = 0; i < 5; i++) {
        ships[i] = nullptr;
    }
}

void Board::afficher() const
{
    cout << "  ";
    for (int j = 0; j < 10; j++)
        cout << j << " ";
    cout << endl;

    for (int i = 0; i < 10; i++) {
        cout << i << " ";
        for (int j = 0; j < 10; j++) {
            if (grid[i][j] == 0)
                cout << ". ";
            else if (grid[i][j] == MISS_CELL)
                cout << "M ";
            else if (grid[i][j] < 0)
                cout << "X ";
            else
                cout << grid[i][j] << " ";
        }
        cout << endl;
    }
}

Ship* Board::gotShot(int l, int c)
{
    if (l < 0 || l >= 10 || c < 0 || c >= 10)
        return nullptr;

    if (!isValid(l, c))
        return nullptr;

    // Water: remember the miss so the same cell cannot be attacked again.
    if (grid[l][c] == 0) {
        grid[l][c] = MISS_CELL;
        return nullptr;
    }

    // Ship cell: mark it as hit and update the corresponding Ship object.
    if (grid[l][c] > 0) {
        int shipId = grid[l][c];
        grid[l][c] = -shipId;

        for (int i = 0; i < nbShips; i++) {
            if (ships[i] != nullptr && ships[i]->id == shipId) {
                ships[i]->gotShot();
                if (ships[i]->isSunk())
                    return ships[i];
                return nullptr;
            }
        }
    }

    return nullptr;
}

bool Board::allShipsSunk() const
{
    if (nbShips == 0)
        return false;

    for (int i = 0; i < nbShips; i++) {
        if (ships[i] == nullptr || !ships[i]->isSunk())
            return false;
    }

    return true;
}

void Board::addShip(Ship* S)
{
    if (S != nullptr && nbShips < 5) {
        ships[nbShips] = S;
        nbShips++;
    }
}

bool Board::isValid(int l, int c) const
{
    if (l < 0 || l >= 10 || c < 0 || c >= 10)
        return false;

    return grid[l][c] >= 0;
}

int Board::cellAt(int l, int c) const
{
    if (l < 0 || l >= 10 || c < 0 || c >= 10)
        return MISS_CELL;

    return grid[l][c];
}

bool Board::checkEmpty(int size, int l, int c, char orientation)
{
    if (l < 0 || l >= 10 || c < 0 || c >= 10)
        return false;

    if (orientation == 'h' || orientation == 'H') {
        if (c + size > 10)
            return false;

        for (int j = c; j < c + size; j++) {
            if (grid[l][j] != 0)
                return false;
        }
        return true;
    }

    if (orientation == 'v' || orientation == 'V') {
        if (l + size > 10)
            return false;

        for (int i = l; i < l + size; i++) {
            if (grid[i][c] != 0)
                return false;
        }
        return true;
    }

    return false;
}

bool Board::placeShip(Ship* S, int l, int c, char orientation)
{
    if (S == nullptr || nbShips >= 5)
        return false;

    if (!checkEmpty(S->size, l, c, orientation))
        return false;

    if (orientation == 'h' || orientation == 'H') {
        for (int j = c; j < c + S->size; j++)
            grid[l][j] = S->id;
    }
    else {
        for (int i = l; i < l + S->size; i++)
            grid[i][c] = S->id;
    }

    addShip(S);
    return true;
}

Board::~Board()
{
    // Board stores non-owning pointers. Player owns and deletes the ships.
}
