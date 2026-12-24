#pragma once
#include <string>
#include "WeaponQuality.h"

struct Weapon
{
    std::string name{"weapon"};
    unsigned int damage{1};
    WeaponQuality quality{WeaponQuality::Common};

    // Реализуем сравнение обычным методом
    //bool isEqual(const Weapon& other) const;
    // Реализация через перегрузку оператора ==
    //axe.isEqual(axe2)
    bool operator==(const Weapon& other) const
    {
        return name == other.name && damage == other.damage && quality == other.quality;
    }

    bool operator!=(const Weapon& other) const
    {
        return !(*this == other);
    }

    bool operator<(const Weapon& other) const
    {
        if (damage != other.damage)
            return damage < other.damage;
        return quality < other.quality;
    }

    bool operator>(const Weapon& other) const
    {
        return other < *this;
    }

    bool operator<=(const Weapon& other) const
    {
        return !(other < *this);
    }

    bool operator>=(const Weapon& other) const
    {
        return !(*this < other);
    }

    // cout << (axe == axe2) << endl;
};
