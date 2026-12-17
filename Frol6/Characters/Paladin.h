#pragma once
#include "Warrior.h"
#include "Wizard.h"

class Paladin : public Warrior, public Wizard
{
public:
    Paladin();
    void Create() override;
    void GetInfo() override;
    void Recalculate() override;
    PlayerClass GetClass() const override;
    const char* GetClassName() const override;
    void SetEquipmentQuality(WeaponQuality quality) override;
    void Save(std::ostream& out) const override;
    bool Load(std::istream& in) override;
    ~Paladin() override;
};
