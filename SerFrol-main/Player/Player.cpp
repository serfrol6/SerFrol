#include "Player.h"
#include <fstream>
#include <utility>
#include "CharacterFactory.h"

void Player::Create(std::unique_ptr<NPC> player)
{
    currentCharacter = std::move(player);
}

NPC* Player::GetCharacter() const
{
    return currentCharacter.get();
}

void Player::GetInfo() const
{
    if (currentCharacter)
        currentCharacter->GetInfo();
}

bool Player::Save(const std::string& filename) const
{
    if (!currentCharacter)
        return false;

    std::ofstream file(filename, std::ios::trunc);
    if (!file)
        return false;

    file << "SERFROL_SAVE_V1" << '\n';
    file << static_cast<int>(currentCharacter->GetClass()) << '\n';
    currentCharacter->Save(file);
    file.close();
    return static_cast<bool>(file);
}

bool Player::Load(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file)
        return false;

    std::string version;
    int type = 0;
    if (!(file >> version >> type) || version != "SERFROL_SAVE_V1")
        return false;

    if (type != static_cast<int>(PlayerClass::Warrior) &&
        type != static_cast<int>(PlayerClass::Wizard) &&
        type != static_cast<int>(PlayerClass::Paladin))
        return false;

    auto hero = CreateCharacter(static_cast<PlayerClass>(type));
    if (!hero || !hero->Load(file))
        return false;

    currentCharacter = std::move(hero);
    return true;
}
