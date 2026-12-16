#pragma once
#include <string>
#include "WeaponQuality.h"

struct Spell
{
    std::string name{"spell"};
    unsigned int damage{1};
    WeaponQuality quality{WeaponQuality::Common};
};
