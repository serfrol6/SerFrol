#include "Paladin.h"
#include <iostream>

Paladin::Paladin()
{
    intellect = 25;
    strenght = 19;
    health = 25;
    damage = 25;
    armor = 15;
}

void Paladin::Create()
{
    std::cout << "Вы создали паладина\nЗадайте имя игрока\n";
    std::cin >> name;
    GetInfo();
    LearnSpell();
    GetWeapon();
}

void Paladin::GetInfo()
{
    NPC::GetInfo();
    std::cout << "Сила: " << strenght << std::endl;
    std::cout << "Интеллект: " << intellect << std::endl;
}

void Paladin::Recalculate()
{
    const auto increase = static_cast<unsigned int>(1 + lvl * (strenght + intellect) * 0.05);
    damage += increase;
    health += increase;
    armor += increase;
}

PlayerClass Paladin::GetClass() const
{
    return PlayerClass::Paladin;
}

const char* Paladin::GetClassName() const
{
    return "Paladin";
}

void Paladin::SetEquipmentQuality(WeaponQuality quality)
{
    Warrior::SetEquipmentQuality(quality);
    Wizard::SetEquipmentQuality(quality);
}

void Paladin::Save(std::ostream& out) const
{
    NPC::Save(out);
    SaveWarrior(out);
    SaveWizard(out);
}

bool Paladin::Load(std::istream& in)
{
    return NPC::Load(in) && LoadWarrior(in) && LoadWizard(in);
}

Paladin::~Paladin()
{
    std::cout << "Паладин отправляется к праотцам" << std::endl;
}
