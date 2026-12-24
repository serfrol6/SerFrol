#include "GameStatistics.h"
#include <iostream>

void GameStatistics::OnLvlUp(const std::string&, int)
{
    ++totalLevelsGained;
}

void GameStatistics::Show() const
{
    std::cout << "Общее количество повышений уровня: " << totalLevelsGained << std::endl;
}

unsigned int GameStatistics::GetTotalLevelsGained() const
{
    return totalLevelsGained;
}
