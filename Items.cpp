#include "Items.hpp"
#include "Characters.hpp"
#include "GameExceptions.hpp"
#include <algorithm>
#include <utility>

BaseItem::BaseItem(std::string name, int requiredExperience)
    : m_name{ std::move(name) }, m_requiredExperience{ requiredExperience } {}

Weapon::Weapon(std::string name, int damage, int requiredExperience)
    : BaseItem{ std::move(name), requiredExperience }, m_damage{ damage } {}

bool Weapon::Use(Hero& hero)
{
    hero.EquipWeapon(*this);
    return true;
}

std::string Weapon::Describe() const
{
    return m_name + " (оружие, урон +" + std::to_string(m_damage) + ")";
}

Armor::Armor(std::string name, int protection, int requiredExperience)
    : BaseItem{ std::move(name), requiredExperience }, m_protection{ protection } {}

bool Armor::Use(Hero& hero)
{
    hero.EquipArmor(*this);
    return true;
}

int Armor::Reduce(int damage) const
{
    return std::max(0, damage - m_protection);
}

std::string Armor::Describe() const
{
    return m_name + " (броня, защита " + std::to_string(m_protection) + ")";
}

Potion::Potion(std::string name, int healAmount)
    : BaseItem{ std::move(name) }, m_healAmount{ healAmount } {}

bool Potion::Use(Hero& hero)
{
    if (m_isUsed)
    {
        throw GameException{ "Зелье уже израсходовано." };
    }
    hero.Heal(m_healAmount);
    m_isUsed = true;
    return true;
}

std::string Potion::Describe() const
{
    return m_name + " (зелье, лечит " + std::to_string(m_healAmount) + ")";
}

void Inventory::Add(std::shared_ptr<BaseItem> item)
{
    m_items.push_back(std::move(item));
}

void Inventory::Remove(const BaseItem& item)
{
    std::erase_if(m_items, [&item](const auto& owned) { return owned.get() == &item; });
}

bool Inventory::Contains(const BaseItem& item) const
{
    return std::ranges::any_of(m_items, [&item](const auto& owned) { return owned.get() == &item; });
}
