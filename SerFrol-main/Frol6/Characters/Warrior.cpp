#include "Warrior.h"
#include <iostream>
#include <utility>
#include <iomanip>
#include <istream>
#include <ostream>
#include <algorithm>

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

Weapon& Warrior::GetWeapon()
{
    if (weapons.empty())
        weapons.push_back({"Кулаки", 1, WeaponQuality::Common});
    return weapons.back();
}

void Warrior::AddWeapon(std::string name, unsigned int damage)
{
    weapons.push_back({std::move(name), damage, WeaponQuality::Common});
}

void Warrior::SortWeapons()
{
    std::sort(weapons.begin(), weapons.end());
}

void Warrior::BestWeapon() const
{
    if (weapons.empty())
    {
        std::cout << "Нет доступного оружия." << std::endl;
        return;
    }

    const auto best = std::max_element(weapons.begin(), weapons.end());
    std::cout << "Лучшее оружие: " << best->name
              << ", Урон: " << best->damage
              << ", Качество: " << static_cast<int>(best->quality) << std::endl;
}

void Warrior::EqualWeapons() const
{
    if (weapons.size() < 2)
    {
        std::cout << "Недостаточно оружия для сравнения." << std::endl;
        return;
    }

    for (std::size_t i = 0; i < weapons.size(); ++i)
        for (std::size_t j = i + 1; j < weapons.size(); ++j)
            if (weapons[i] == weapons[j])
                std::cout << "Оружие " << weapons[i].name << " и "
                          << weapons[j].name << " одинаковое." << std::endl;
}

void Warrior::ShowWeapons() const
{
    for (const auto& weapon : weapons)
        std::cout << "Название: " << weapon.name
                  << " | Урон: " << weapon.damage
                  << " | Качество: " << static_cast<int>(weapon.quality) << std::endl;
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
        if (quality < 0 || quality > 5)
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
