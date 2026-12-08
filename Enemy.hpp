#pragma once

#include <cstdint>
#include <functional>
#include <string>

class Enemy
{
private:
    std::string m_name;
    std::int32_t m_health;
    std::function<std::int32_t(std::int32_t)> m_attackRule;

public:
    Enemy(const std::string& name, std::int32_t health, std::function<std::int32_t(std::int32_t)> attackRule);

    [[nodiscard]] const std::string& GetName() const;
    [[nodiscard]] std::int32_t GetHealth() const;
    [[nodiscard]] bool IsAlive() const;

    void SetAttackRule(std::function<std::int32_t(std::int32_t)> attackRule);
    [[nodiscard]] std::int32_t Attack(std::int32_t round) const;

    void TakeDamage(std::int32_t damage);
};
