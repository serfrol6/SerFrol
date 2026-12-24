#pragma once
#include "NPC.h"
#include "Weapon.h"
#include <vector>
#include <string>

class Warrior : virtual public NPC
{
protected:
    short strenght{21};
    std::vector<Weapon> weapons;
    void SaveWarrior(std::ostream& out) const;
    bool LoadWarrior(std::istream& in);

public:
    Warrior();
    Warrior(std::string name, unsigned int lvl = 1);
    void Create() override;
    void GetInfo() override;
    Weapon& GetWeapon();
    void AddWeapon(std::string name, unsigned int damage);
    void SortWeapons();
    void BestWeapon() const;
    void EqualWeapons() const;
    void ShowWeapons() const;
    void Recalculate() override;
    PlayerClass GetClass() const override;
    const char* GetClassName() const override;
    void SetEquipmentQuality(WeaponQuality quality) override;
    void Save(std::ostream& out) const override;
    bool Load(std::istream& in) override;
    ~Warrior() override;
};
