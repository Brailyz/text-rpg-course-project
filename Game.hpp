#pragma once
#include "World.hpp"
#include <memory>

class Game
{
private:
    std::unique_ptr<Hero> m_hero;
    std::vector<std::shared_ptr<Location>> m_locations;
    std::shared_ptr<Location> m_current;
    std::shared_ptr<Quest> m_mainQuest;

    void CreateWorld();
    void Travel();
    void TalkToNPC();
    void PickUpItem();
    void UseInventory();
    void Fight();
    void ShowStatus() const;

public:
    void Run();
};
