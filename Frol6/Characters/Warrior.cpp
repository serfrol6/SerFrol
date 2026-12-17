#include "Warrior.h"
#include <iostream>
#include <utility>
#include <iomanip>
#include <istream>
#include <ostream>

Warrior::Warrior()
{
    damage = 20;
    health = 30;
    armor = 15;
}

Warrior::Warrior(std::string name, unsigned int lvl)
{
    this->name = std::move(name);
    for (unsigned int i = 1; i < lvl; ++i) LvlUp();
    this->lvl = static_cast<short>(lvl);
}

void Warrior::Create()
{
    std::cout << "Вы создали воина\nЗадайте имя игрока\n";
    std::cin >> name;
    GetInfo();
    GetWeapon();
}

void Warrior::GetInfo()
{
    NPC::GetInfo();
    std::cout << "Сила " << strenght << std::endl;
}

void Warrior::GetWeapon()
{
    if (weapons.empty())
    {
        Weapon weapon;
        weapon.damage = 1;
        weapon.name = "Кулаки";
        weapons.push_back(weapon);
    }
    std::cout << name << " взял в руки оружие " << weapons[0].name << std::endl;
    std::cout << "Добавка к урону = " << weapons[0].damage << std::endl;
}

void Warrior::Recalculate()
{
    damage += static_cast<unsigned int>(1 + lvl * strenght * 0.1);
    health += static_cast<unsigned int>(1 + lvl * strenght * 0.1);
    armor += static_cast<unsigned int>(1 + lvl * strenght * 0.1);
}

PlayerClass Warrior::GetClass() const
{
    return PlayerClass::Warrior;
}

const char* Warrior::GetClassName() const
{
    return "Warrior";
}

void Warrior::SetEquipmentQuality(WeaponQuality quality)
{
    if (weapons.empty())
        weapons.push_back({"Кулаки", 1, quality});
    else
        weapons.front().quality = quality;
}

void Warrior::SaveWarrior(std::ostream& out) const
{
    out << strenght << '\n' << weapons.size() << '\n';
    for (const Weapon& weapon : weapons)
        out << std::quoted(weapon.name) << ' ' << weapon.damage << ' '
            << static_cast<int>(weapon.quality) << '\n';
}

bool Warrior::LoadWarrior(std::istream& in)
{
    std::size_t count = 0;
    if (!(in >> strenght >> count) || count > 1000)
        return false;
    weapons.clear();
    for (std::size_t i = 0; i < count; ++i)
    {
        Weapon weapon;
        int quality = 0;
        if (!(in >> std::quoted(weapon.name) >> weapon.damage >> quality))
            return false;
        if (quality < 0 || quality > 4)
            return false;
        weapon.quality = static_cast<WeaponQuality>(quality);
        weapons.push_back(weapon);
    }
    return true;
}

void Warrior::Save(std::ostream& out) const
{
    NPC::Save(out);
    SaveWarrior(out);
}

bool Warrior::Load(std::istream& in)
{
    return NPC::Load(in) && LoadWarrior(in);
}

Warrior::~Warrior()
{
    std::cout << name << " пал смертью храбрых" << std::endl;
}
