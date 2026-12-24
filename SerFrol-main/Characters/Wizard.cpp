#include "Wizard.h"
#include <iostream>
#include <utility>
#include <iomanip>
#include <istream>
#include <ostream>
#include <algorithm>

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

Spell& Wizard::LearnSpell()
{
    if (spells.empty())
        spells.push_back({"Вспышка", 1, WeaponQuality::Common});
    return spells.back();
}

void Wizard::AddSpell(std::string name, unsigned int damage)
{
    spells.push_back({std::move(name), damage, WeaponQuality::Common});
}

void Wizard::SortSpells()
{
    std::sort(spells.begin(), spells.end());
}

void Wizard::BestSpell() const
{
    if (spells.empty())
    {
        std::cout << "Нет доступных заклинаний." << std::endl;
        return;
    }

    const auto best = std::max_element(spells.begin(), spells.end());
    std::cout << "Лучшее заклинание: " << best->name
              << ", Урон: " << best->damage
              << ", Качество: " << static_cast<int>(best->quality) << std::endl;
}

void Wizard::EqualSpells() const
{
    if (spells.size() < 2)
    {
        std::cout << "Недостаточно заклинаний для сравнения." << std::endl;
        return;
    }

    for (std::size_t i = 0; i < spells.size(); ++i)
        for (std::size_t j = i + 1; j < spells.size(); ++j)
            if (spells[i] == spells[j])
                std::cout << "Заклинания " << spells[i].name << " и "
                          << spells[j].name << " одинаковые." << std::endl;
}

void Wizard::ShowSpells() const
{
    for (const auto& spell : spells)
        std::cout << "Название: " << spell.name
                  << " | Урон: " << spell.damage
                  << " | Качество: " << static_cast<int>(spell.quality) << std::endl;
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
        if (quality < 0 || quality > 5)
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
