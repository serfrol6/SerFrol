#pragma once
#include "NPC.h"
#include <memory>
#include <string>

class Player
{
private:
    std::unique_ptr<NPC> currentCharacter;
public:
    void Create(std::unique_ptr<NPC> player);
    NPC* GetCharacter() const;
    void GetInfo() const;
    bool Save(const std::string& filename) const;
    bool Load(const std::string& filename);
};
