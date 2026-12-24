//#define NOMINMAX
//#include <Windows.h>

#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <imgui-SFML.h>
#include <iostream>
#include <cstring>
#include <utility>
#include "NPC.h"
#include "Player.h"
#include "PlayerClass.h"
#include "GameState.h"
#include "CharacterFactory.h"
#include "GameEvents.h"
#include "GameLog.h"
#include "GameStatistics.h"

using namespace std;

int main()
{
    //SetConsoleCP(CP_UTF8);
    //SetConsoleOutputCP(CP_UTF8);
    //setlocale(LC_ALL, ".UTF8");
    setlocale(LC_ALL, "Ru");

    sf::RenderWindow window(sf::VideoMode({1100, 720}), "SerFrol");
    window.setFramerateLimit(60);

    if (!ImGui::SFML::Init(window))
        return 1;

    Player player;
    GameEvents events;
    GameLog gameLog;
    GameStatistics statistics;
    events.Subscribe(gameLog);
    events.Subscribe(statistics);

    GameState state = GameState::MainMenu;
    int selectedClass = 0;
    int selectedQuality = 0;
    char characterName[64] = "SerFrol";
    const char* classes[] = {"Warrior", "Wizard", "Paladin"};
    const char* qualities[] = {"Common", "Uncommon", "Rare", "Epic", "Legendary"};
    const PlayerClass classValues[] = {
        PlayerClass::Warrior, PlayerClass::Wizard, PlayerClass::Paladin
    };
    const WeaponQuality qualityValues[] = {
        WeaponQuality::Common, WeaponQuality::Uncommon,
        WeaponQuality::Rare, WeaponQuality::Epic, WeaponQuality::Legendary
    };

    sf::Clock clock;

    while (window.isOpen())
    {
        while (const auto event = window.pollEvent())
        {
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        if (!window.isOpen())
            break;

        ImGui::SFML::Update(window, clock.restart());

        ImGui::SetNextWindowPos(ImVec2(35, 30), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(520, 610), ImGuiCond_FirstUseEver);

        if (ImGui::Begin("SerFrol - Adventure"))
        {
            ImGui::Text("A small RPG project");
            ImGui::Separator();

            switch (state)
            {
            case GameState::MainMenu:
            {
                ImGui::Text("Main menu");
                NPC* hero = player.GetCharacter();
                if (hero)
                    ImGui::Text("Current hero: %s", hero->GetClassName());
                else
                    ImGui::Text("No character selected");

                if (ImGui::Button("Create character", ImVec2(220, 38)))
                    state = GameState::CharacterCreation;
                if (ImGui::Button("Story", ImVec2(220, 38)))
                    state = GameState::Story;
                if (ImGui::Button("Character information", ImVec2(220, 38)))
                    state = GameState::CharacterInfo;
                if (ImGui::Button("Game statistics", ImVec2(220, 38)))
                    state = GameState::Statistics;
                if (ImGui::Button("Save character", ImVec2(220, 38)))
                {
                    if (player.Save("save.txt"))
                        ImGui::OpenPopup("Save result");
                    else
                        ImGui::OpenPopup("Save error");
                }
                if (ImGui::Button("Load character", ImVec2(220, 38)))
                {
                    if (player.Load("save.txt"))
                    {
                        if (player.GetCharacter() != nullptr)
                            player.GetCharacter()->SetEvents(events);
                        ImGui::OpenPopup("Load result");
                    }
                    else
                        ImGui::OpenPopup("Load error");
                }
                if (ImGui::Button("Exit", ImVec2(220, 38)))
                    state = GameState::Exit;

                if (ImGui::BeginPopupModal("Save result", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
                {
                    ImGui::Text("Character saved to save.txt");
                    if (ImGui::Button("OK")) ImGui::CloseCurrentPopup();
                    ImGui::EndPopup();
                }
                if (ImGui::BeginPopupModal("Save error", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
                {
                    ImGui::Text("There is no character to save or file error.");
                    if (ImGui::Button("OK")) ImGui::CloseCurrentPopup();
                    ImGui::EndPopup();
                }
                if (ImGui::BeginPopupModal("Load result", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
                {
                    ImGui::Text("Character loaded.");
                    if (ImGui::Button("OK")) ImGui::CloseCurrentPopup();
                    ImGui::EndPopup();
                }
                if (ImGui::BeginPopupModal("Load error", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
                {
                    ImGui::Text("Save file was not found or is damaged.");
                    if (ImGui::Button("OK")) ImGui::CloseCurrentPopup();
                    ImGui::EndPopup();
                }
                break;
            }
            case GameState::CharacterCreation:
            {
                ImGui::Text("Character creation");
                ImGui::Combo("Class", &selectedClass, classes, 3);
                ImGui::Combo("Equipment quality", &selectedQuality, qualities, 5);
                ImGui::InputText("Name", characterName, sizeof(characterName));

                if (ImGui::Button("Create", ImVec2(150, 34)))
                {
                    auto newHero = CreateCharacter(classValues[selectedClass]);
                    if (newHero)
                    {
                        newHero->SetName(characterName);
                        newHero->SetEquipmentQuality(qualityValues[selectedQuality]);
                        newHero->SetEvents(events);
                        player.Create(std::move(newHero));
                        state = GameState::MainMenu;
                    }
                }
                ImGui::SameLine();
                if (ImGui::Button("Back", ImVec2(150, 34)))
                    state = GameState::MainMenu;
                break;
            }
            case GameState::Story:
            {
                ImGui::TextWrapped("A caravan disappeared on the old road. Tracks lead toward the ruins beyond the forest. Your journey starts here.");
                ImGui::Spacing();
                if (ImGui::Button("Back", ImVec2(150, 34)))
                    state = GameState::MainMenu;
                break;
            }
            case GameState::CharacterInfo:
            {
                NPC* hero = player.GetCharacter();
                if (hero == nullptr)
                {
                    ImGui::Text("Create or load a character first.");
                }
                else
                {
                    ImGui::Text("Class: %s", hero->GetClassName());
                    ImGui::Text("Level: %d", static_cast<int>(hero->GetLevel()));
                    ImGui::Text("Health: %u", hero->GetHealth());
                    ImGui::Text("Damage: %u", hero->GetDamage());
                    ImGui::Text("Armor: %u", hero->GetArmor());
                    if (ImGui::Button("Level up", ImVec2(150, 34)))
                        hero->LvlUp();
                }
                if (ImGui::Button("Back", ImVec2(150, 34)))
                    state = GameState::MainMenu;
                break;
            }
            case GameState::Statistics:
            {
                ImGui::Text("Game statistics");
                ImGui::Separator();
                ImGui::Text("Level-ups during this session: %u",
                            statistics.GetTotalLevelsGained());
                if (ImGui::Button("Back", ImVec2(150, 34)))
                    state = GameState::MainMenu;
                break;
            }
            case GameState::Exit:
                window.close();
                break;
            }
        }
        ImGui::End();

        window.clear(sf::Color(24, 28, 38));
        ImGui::SFML::Render(window);
        window.display();

        if (state == GameState::Exit)
            window.close();
    }

    ImGui::SFML::Shutdown(window);
    return 0;
}
