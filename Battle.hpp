#pragma once
#include "Characters.hpp"
#include <memory>
#include <vector>

class Battle
{
private:
    Hero& m_hero;
    std::vector<std::shared_ptr<Enemy>> m_enemies;
    int m_round{ 0 };
    bool m_isPowerUsed{ false };

public:
    Battle(Hero& hero, std::vector<std::shared_ptr<Enemy>> enemies);
    void Start();
    void HeroAttack(Enemy& target);
    void HeroDefend();
    void HeroPowerStrike(Enemy& target);
    void HeroUseItem(const std::shared_ptr<BaseItem>& item);
    void EnemyTurn();
    [[nodiscard]] bool IsFinished() const;
    [[nodiscard]] bool IsVictory() const;
    void GiveRewards();
};
