#include "Tank.h"

Tank::Tank():Ship("Tank", 5)
{
}

int Tank::calculatePoints() const {
	return 80;
}
