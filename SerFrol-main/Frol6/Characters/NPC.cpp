#include "NPC.h"
#include "GameEvents.h"
#include <iostream>
#include <istream>
#include <iomanip>
#include <ostream>

using namespace std;

unsigned int NPC::GetDamage() const //геттер
{
    return damage;
}

unsigned int NPC::GetHealth() const
{
    return health;
}

unsigned int NPC::GetArmor() const
{
    return armor;
}

short NPC::GetLevel() const
{
    return lvl;
}

void NPC::SetHealth(unsigned int health) //сеттер
{
    this->health = health;
}

void NPC::SetName(const std::string& value)
{
    name = value;
}

const std::string& NPC::GetName() const
{
    return name;
}

void NPC::GetInfo()
{
    cout << "Имя: " << name << endl;
    cout << "Здоровье: " << health << endl;
    cout << "Урон: " << damage << endl;
    cout << "Уровень: " << lvl << endl;
    cout << "Броня: " << armor << endl;
}

void NPC::Create() //создать нпс нельзя поэтому он виртуальный и весь класс тоже
{
}

void NPC::LvlUp()
{
    lvl += 1;
    cout << name << " повысил уровень персонажа " << endl;
    Recalculate();
    if (events != nullptr)
        events->NotifyLvlUp(name, lvl);
}

void NPC::SetEvents(GameEvents& value)
{
    events = &value;
}

void NPC::Recalculate() // кастомизировать для война и вошебника зависимости от интеллекта/силы
{
    damage += (1 + lvl * 0.1);
    health += (1 + lvl * 0.1);
    armor += (1 + lvl * 0.1);
}

PlayerClass NPC::GetClass() const
{
    return static_cast<PlayerClass>(0);
}

const char* NPC::GetClassName() const
{
    return "NPC";
}

void NPC::SetEquipmentQuality(WeaponQuality)
{
}

void NPC::Save(std::ostream& out) const
{
    out << std::quoted(name) << '\n'
        << lvl << '\n'
        << health << '\n'
        << damage << '\n'
        << armor << '\n'
        << isEnemy << '\n';
}

bool NPC::Load(std::istream& in)
{
    return static_cast<bool>(in >> std::quoted(name) >> lvl >> health >> damage >> armor >> isEnemy);
}

void TakeDamage(NPC* npc, unsigned int damage)
{
    if (npc == nullptr)
    {
        cout << "Персонаж не выбран.\n";
        return;
    }
    npc->health = damage >= npc->health ? 0 : npc->health - damage;
    cout << "Вы получили " << damage << " едениц урона ";
    cout << " Текущее здоровье = " << npc->health;
}
