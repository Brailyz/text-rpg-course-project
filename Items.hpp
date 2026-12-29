#pragma once
#include "Describable.hpp"
#include <memory>
#include <string>
#include <vector>

class Hero;

class BaseItem : public IDescribable
{
protected:
    std::string m_name;
    int m_requiredExperience;

public:
    explicit BaseItem(std::string name, int requiredExperience = 0);

    [[nodiscard]] const std::string& GetName() const { return m_name; }
    [[nodiscard]] bool CanBeUsedBy(int experience) const { return experience >= m_requiredExperience; }
    [[nodiscard]] int GetRequiredExperience() const { return m_requiredExperience; }
    [[nodiscard]] virtual bool IsConsumed() const { return false; }
    virtual bool Use(Hero& hero) = 0;
};

class Weapon final : public BaseItem
{
private:
    int m_damage;

public:
    Weapon(std::string name, int damage, int requiredExperience = 0);
    bool Use(Hero& hero) override;
    [[nodiscard]] int CalculateDamage(int base) const { return base + m_damage; }
    [[nodiscard]] std::string Describe() const override;
};

class Armor final : public BaseItem
{
private:
    int m_protection;

public:
    Armor(std::string name, int protection, int requiredExperience = 0);
    bool Use(Hero& hero) override;
    [[nodiscard]] int Reduce(int damage) const;
    [[nodiscard]] std::string Describe() const override;
};

class Potion final : public BaseItem
{
private:
    int m_healAmount;
    bool m_isUsed{ false };

public:
    Potion(std::string name, int healAmount);
    bool Use(Hero& hero) override;
    [[nodiscard]] bool IsConsumed() const override { return m_isUsed; }
    [[nodiscard]] std::string Describe() const override;
};

class Inventory
{
private:
    std::vector<std::shared_ptr<BaseItem>> m_items;

public:
    void Add(std::shared_ptr<BaseItem> item);
    void Remove(const BaseItem& item);
    [[nodiscard]] bool Contains(const BaseItem& item) const;
    [[nodiscard]] const std::vector<std::shared_ptr<BaseItem>>& GetItems() const { return m_items; }
};
