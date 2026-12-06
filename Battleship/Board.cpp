#include "Board.h"

Board::Board()
{
	for (int i = 0;i < 10;i++) {
		for (int j = 0;j < 10;j++) {
			this->grid[i][j] = 0;
		}
	}
	this->nbShips = 0;
}

void Board::afficher()const
{
    cout << "  ";

    for (int j = 0; j < 10; j++)
        cout << j << " ";

    cout << endl;

    for (int i = 0; i < 10; i++)
    {
        cout << i << " ";

        for (int j = 0; j < 10; j++)
        {
            if (grid[i][j] == 0)
                cout << ". ";
            else
                cout << grid[i][j] << " ";
        }

        cout << endl;
        cout << "\n";
    }
}




Ship* Board::gotShot(int l, int c) {
    if (l < 0 || l >=10 || c < 0 || c>=10)
        return nullptr;
    if (grid[l][c] > 0) {
        int id = grid[l][c];
        grid[l][c] = -grid[l][c];
        cout << "Hit!" << endl;
        for (int i = 0;i < this->nbShips;i++) {
            if (ships[i]->id == id) {
                this->ships[i]->gotShot();
                if (this->ships[i]->isSunk()) {
                    cout << "Ship " << this->ships[i]->name << " Has sunk!" << endl;
                    return this->ships[i];
                }
                return nullptr;
            }
            
        }
        return nullptr;
    }
    else if(grid[l][c]==0){
        cout << "Miss!" << endl;
        return nullptr;
    }
    else if (grid[l][c] < 0) {
        cout << "Already Hit!" << endl;
        return nullptr;
    }
}

bool Board::allShipsSunk() const
{
    if (this->nbShips == 0)
        return false;
    for (int i = 0;i < this->nbShips;i++) {
        if (!(this->ships[i]->isSunk()))
            return false;
    }
    return true;
}

void Board::addShip(Ship* S)
{
    if (nbShips < 5) {
        ships[nbShips] = S;
        nbShips++;
    }
}

bool Board::isValid(int l, int c) const
{
    if (grid[l][c] < 0) {
        return false;
    }
    return true;
}

bool Board::checkEmpty(int size, int l, int c, char o)
{
    int e = 0;
    int tc = c;
    int tl = l;
    
    if (o == 'h' || o == 'H') {
        if (c + size > 10)
            return false;
        for (int i = 0;i < size; i++) {
            if (this->grid[l][tc] == 0) {
                e++;
            }
            tc++;
        }
    }
    else if (o == 'v' || o == 'V') {
        if (l + size > 10)
            return false;
        for (int i = 0;i < size; i++) {
            if (this->grid[tl][c] == 0) {
                e++;
            }
            tl++;
        }
    }
    else {
        cout << "invalid orientation key!" << endl;
        return false;
    }
    
    return (size == e);
}

bool Board::placeShip(Ship* S, int l, int c, char orient)
{
    if (this->nbShips >= 5) {
        cout << "can't add anymore ships!" << endl;
        return false;
    }
    if (l < 0 || l>9 || c < 0 || c>9)
        return false;
    int tc = c, tl = l;
    
    if (!(this->checkEmpty(S->size, l, c, orient))){
        return false;
    }
    for (int i = 0;i < S->size;i++) {
        if (orient == 'h' || orient == 'H') {
            this->grid[l][tc++] = S->id;
        }
        else if (orient == 'v' || orient == 'V') {
            this->grid[tl++][c] = S->id;
        }
    }
    this->addShip(S);
    cout <<S->name<< " placed!" << endl;
    return true;
}


Board::~Board() {

}


