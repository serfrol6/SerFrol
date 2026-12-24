#pragma once
#include <iosfwd>
#include <string>
#include "PlayerClass.h"
#include "WeaponQuality.h"

class GameEvents;

class NPC
{
protected:
    std::string name{ "npc" };
    unsigned int damage{ 2 };
    unsigned int health{ 10 };
    short lvl = 1;
    unsigned int armor = 5;

private:
    bool isEnemy = true;
    GameEvents* events = nullptr;

public:
    unsigned int GetDamage() const;//геттер
    unsigned int GetHealth() const;
    unsigned int GetArmor() const;
    short GetLevel() const;
    void SetHealth(unsigned int health); //сеттер
    void SetName(const std::string& value);
    const std::string& GetName() const;
    virtual void GetInfo();
    virtual void Create(); //создать нпс нельзя поэтому он виртуальный и весь класс тоже
    void LvlUp();
    void SetEvents(GameEvents& value);
    virtual void Recalculate(); // кастомизировать для война и вошебника зависимости от интеллекта/силы
    virtual PlayerClass GetClass() const;
    virtual const char* GetClassName() const;
    virtual void SetEquipmentQuality(WeaponQuality quality);
    virtual void Save(std::ostream& out) const;
    virtual bool Load(std::istream& in);

    friend void TakeDamage(NPC* npc, unsigned int damage);

    virtual ~NPC() = default;
};

void TakeDamage(NPC* npc, unsigned int damage);
