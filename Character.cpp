#include "Character.hpp"

#include "DamagePolicies.hpp"
#include "GameExceptions.hpp"
#include "Potion.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <utility>

Character::Character(const std::string& name, std::int32_t health, std::int32_t maxHealth)
    : m_name{ name }
    , m_health{ health }
    , m_maxHealth{ maxHealth }
    , m_inventory{ *this }
    , m_policy{ std::make_unique<NoProtection>() }
{
    if (maxHealth <= 0 || health <= 0 || health > maxHealth)
    {
        throw InvalidHealthException{ health, maxHealth };
    }
}

Character::~Character() noexcept
{
    std::cout << "Destroying character: " << m_name << '\n';
}

const std::string& Character::GetName() const
{
    return m_name;
}

std::int32_t Character::GetHealth() const
{
    return m_health;
}

std::int32_t Character::GetMaxHealth() const
{
    return m_maxHealth;
}

Gold Character::GetGold() const
{
    return m_gold;
}

std::int32_t Character::GetExperience() const
{
    return m_experience;
}

void Character::AddGold(Gold amount)
{
    m_gold += amount;
    std::cout << m_name << " receives " << amount << ", gold " << m_gold << '\n';
}

void Character::AddExperience(std::int32_t points)
{
    if (points < 0)
    {
        throw std::invalid_argument{ "Experience must not be negative" };
    }

    m_experience += points;
    std::cout << m_name << " gains experience: +" << points << ", total " << m_experience << '\n';
}

void Character::TakeDamage(std::int32_t damage)
{
    if (damage < 0)
    {
        throw InvalidDamageException{ damage };
    }

    const auto realDamage = m_policy->Reduce(damage);
    m_health = std::max(0, m_health - realDamage);

    std::cout << m_name << " takes damage: " << damage << " -> " << realDamage
        << " (" << m_policy->GetName() << "), health " << m_health << '\n';
}

void Character::SetDamagePolicy(std::unique_ptr<IDamagePolicy> policy)
{
    if (policy == nullptr)
    {
        throw std::invalid_argument{ "Damage policy must not be empty" };
    }

    m_policy = std::move(policy);
}

void Character::AddItem(const std::shared_ptr<BaseItem>& item)
{
    m_inventory.AddItem(item);
}

void Character::RemoveItem(const BaseItem* item)
{
    m_inventory.RemoveItem(item);
}

void Character::UseItem(const std::shared_ptr<BaseItem>& item)
{
    if (item == nullptr)
    {
        throw std::invalid_argument{ "Can't use empty item" };
    }

    m_inventory.UseItem(item.get());
    m_lastUsedItem = item;
}

std::shared_ptr<BaseItem> Character::FindItem(std::string_view name) const
{
    return m_inventory.FindItem(name);
}

std::shared_ptr<BaseItem> Character::FindItem(std::int32_t inventoryNumber) const
{
    return m_inventory.FindItem(inventoryNumber);
}

Gold Character::GetInventoryValue() const
{
    return m_inventory.GetSellableValue();
}

void Character::SortInventoryByName()
{
    m_inventory.SortByName();
}

std::shared_ptr<BaseItem> Character::FindMostExpensiveItem() const
{
    return m_inventory.FindMostExpensive();
}

std::size_t Character::RemoveSoldItems()
{
    return m_inventory.RemoveSoldItems();
}

std::shared_ptr<BaseItem> Character::FindUsefulPotion() const
{
    return m_inventory.FindItemIf([this](const BaseItem& item) {
        const auto* potion = dynamic_cast<const Potion*>(&item);
        return potion != nullptr && potion->GetHealAmount() <= m_maxHealth - m_health;
        });
}

void Character::ShowLastUsedItem() const
{
    if (const auto item = m_lastUsedItem.lock())
    {
        std::cout << "Last used item is still alive: " << item->GetName() << '\n';
    }
    else
    {
        std::cout << "Last used item no longer exists\n";
    }
}

void Character::ShowInventory() const
{
    m_inventory.ShowItems();
}

void Character::ShowInfo() const
{
    std::cout << "Character: " << m_name << '\n';
    std::cout << "Health: " << m_health << '/' << m_maxHealth << '\n';
    std::cout << "Gold: " << m_gold << ", experience: " << m_experience << '\n';
}
