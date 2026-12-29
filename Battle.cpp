#include "Battle.hpp"
#include "GameExceptions.hpp"
#include <algorithm>
#include <iostream>
#include <utility>

Battle::Battle(Hero& hero, std::vector<std::shared_ptr<Enemy>> enemies)
    : m_hero{ hero }, m_enemies{ std::move(enemies) } {}

void Battle::Start()
{
    if (m_enemies.empty() || !m_hero.IsAlive())
    {
        throw GameException{ "Бой невозможен." };
    }
    m_round = 1;
    std::cout << "\n*** Начинается бой! ***\n";
}

void Battle::HeroAttack(Enemy& target)
{
    m_hero.Attack(target);
}

void Battle::HeroPowerStrike(Enemy& target)
{
    if (m_isPowerUsed)
    {
        throw GameException{ "Мощный удар можно применить только раз за бой." };
    }
    m_hero.Attack(target, 2);
    m_isPowerUsed = true;
}

void Battle::HeroDefend()
{
    m_hero.SetDefending(true);
    std::cout << m_hero.GetName() << " защищается: урон в этом раунде вдвое меньше.\n";
}

void Battle::HeroUseItem(const std::shared_ptr<BaseItem>& item)
{
    m_hero.Use(item);
}

void Battle::EnemyTurn()
{
    for (const auto& enemy : m_enemies)
    {
        if (enemy->IsAlive() && m_hero.IsAlive())
        {
            enemy->Attack(m_hero);
        }
    }
    m_hero.SetDefending(false);
    ++m_round;
}

bool Battle::IsVictory() const
{
    return m_hero.IsAlive()
        && std::ranges::none_of(m_enemies, [](const auto& enemy) { return enemy->IsAlive(); });
}

bool Battle::IsFinished() const
{
    return !m_hero.IsAlive() || IsVictory();
}

void Battle::GiveRewards()
{
    if (!IsVictory())
    {
        throw GameException{ "Награда выдаётся только за победу." };
    }
    for (const auto& enemy : m_enemies)
    {
        enemy->GiveReward(m_hero);
    }
    m_enemies.clear();
}
