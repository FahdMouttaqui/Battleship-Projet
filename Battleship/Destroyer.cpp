#include "Destroyer.h"

Destroyer::Destroyer():Ship("Destroyer", 4)
{
}

int Destroyer::calculatePoints() const {
	return 50;
}
