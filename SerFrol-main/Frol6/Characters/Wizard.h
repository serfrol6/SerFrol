#pragma once

#include "NPC.h"
#include "Spell.h"
#include <vector>
#include <string>

class Wizard : virtual public NPC
{
protected:
    short intellect{29};
    std::vector<Spell> spells;
    void SaveWizard(std::ostream& out) const;
    bool LoadWizard(std::istream& in);

public:
    Wizard();
    Wizard(std::string name, unsigned int lvl = 1);
    void Create() override;
    void GetInfo() override;
    Spell& LearnSpell();
    void AddSpell(std::string name, unsigned int damage);
    void SortSpells();
    void BestSpell() const;
    void EqualSpells() const;
    void ShowSpells() const;
    void Recalculate() override;
    PlayerClass GetClass() const override;
    const char* GetClassName() const override;
    void SetEquipmentQuality(WeaponQuality quality) override;
    void Save(std::ostream& out) const override;
    bool Load(std::istream& in) override;
    ~Wizard() override;
};
