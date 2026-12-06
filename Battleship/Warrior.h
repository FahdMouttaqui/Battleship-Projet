#pragma once
#include "Ship.h"
#include <iostream>
#include <string>
using namespace std;
class Warrior :
    public Ship
{
private:

public:
    Warrior();
    int calculatePoints() const override;
};

