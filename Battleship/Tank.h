#pragma once
#include "Ship.h"
class Tank :
    public Ship
{
private:

public:
    Tank();
    int calculatePoints() const;
};

