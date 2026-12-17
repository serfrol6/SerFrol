#include "Wizard.h"
#include <iostream>
#include <utility>
#include <iomanip>
#include <istream>
#include <ostream>

Wizard::Wizard()
{
    damage = 27;
    health = 21;
    armor = 10;
}

Wizard::Wizard(std::string name, unsigned int lvl)
{
    this->name = std::move(name);
    for (unsigned int i = 1; i < lvl; ++i) LvlUp();
    this->lvl = static_cast<short>(lvl);
}

void Wizard::Create()
{
    std::cout << "Вы создали мага\nЗадайте имя игрока\n";
    std::cin >> name;
    GetInfo();
    LearnSpell();
}

void Wizard::GetInfo()
{
    NPC::GetInfo();
    std::cout << "Интеллект: " << intellect << std::endl;
}

void Wizard::LearnSpell()
{
    if (spells.empty())
    {
        Spell spell;
        spell.damage = 1;
        spell.name = "Вспышка";
        spells.push_back(spell);
    }
    std::cout << name << " изучил заклинание " << spells[0].name << std::endl;
    std::cout << "Добавка к урону = " << spells[0].damage << std::endl;
}

void Wizard::Recalculate()
{
    damage += static_cast<unsigned int>(1 + lvl * intellect * 0.1);
    health += static_cast<unsigned int>(1 + lvl * intellect * 0.1);
    armor += static_cast<unsigned int>(1 + lvl * intellect * 0.1);
}

PlayerClass Wizard::GetClass() const
{
    return PlayerClass::Wizard;
}

const char* Wizard::GetClassName() const
{
    return "Wizard";
}

void Wizard::SetEquipmentQuality(WeaponQuality quality)
{
    if (spells.empty())
        spells.push_back({"Вспышка", 1, quality});
    else
        spells.front().quality = quality;
}

void Wizard::SaveWizard(std::ostream& out) const
{
    out << intellect << '\n' << spells.size() << '\n';
    for (const Spell& spell : spells)
        out << std::quoted(spell.name) << ' ' << spell.damage << ' '
            << static_cast<int>(spell.quality) << '\n';
}

bool Wizard::LoadWizard(std::istream& in)
{
    std::size_t count = 0;
    if (!(in >> intellect >> count) || count > 1000)
        return false;
    spells.clear();
    for (std::size_t i = 0; i < count; ++i)
    {
        Spell spell;
        int quality = 0;
        if (!(in >> std::quoted(spell.name) >> spell.damage >> quality))
            return false;
        if (quality < 0 || quality > 4)
            return false;
        spell.quality = static_cast<WeaponQuality>(quality);
        spells.push_back(spell);
    }
    return true;
}

void Wizard::Save(std::ostream& out) const
{
    NPC::Save(out);
    SaveWizard(out);
}

bool Wizard::Load(std::istream& in)
{
    return NPC::Load(in) && LoadWizard(in);
}

Wizard::~Wizard()
{
    std::cout << name << " испускает дух" << std::endl;
}
