#include "Enemy.hpp"

#include "GameExceptions.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <utility>

Enemy::Enemy(const std::string& name, std::int32_t health,
    std::function<std::int32_t(std::int32_t)> attackRule)
    : m_name{ name }
    , m_health{ health }
    , m_attackRule{ std::move(attackRule) }
{
    if (health <= 0)
    {
        throw InvalidHealthException{ health, health };
    }

    if (!m_attackRule)
    {
        throw std::invalid_argument{ "Attack rule must not be empty" };
    }
}

const std::string& Enemy::GetName() const
{
    return m_name;
}

std::int32_t Enemy::GetHealth() const
{
    return m_health;
}

bool Enemy::IsAlive() const
{
    return m_health > 0;
}

void Enemy::SetAttackRule(std::function<std::int32_t(std::int32_t)> attackRule)
{
    if (!attackRule)
    {
        throw std::invalid_argument{ "Attack rule must not be empty" };
    }

    m_attackRule = std::move(attackRule);
}

std::int32_t Enemy::Attack(std::int32_t round) const
{
    if (!IsAlive())
    {
        throw DeadCharacterException{ m_name };
    }

    return m_attackRule(round);
}

void Enemy::TakeDamage(std::int32_t damage)
{
    if (damage < 0)
    {
        throw InvalidDamageException{ damage };
    }

    m_health = std::max(0, m_health - damage);

    std::cout << m_name << " takes damage: " << damage << ", health " << m_health << '\n';
}
