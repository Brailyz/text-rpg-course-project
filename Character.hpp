#pragma once

#include "BaseItem.hpp"
#include "Gold.hpp"
#include "IDamagePolicy.hpp"
#include "Inventory.hpp"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>

class Character
{
private:
    std::string m_name;
    std::int32_t m_health;
    std::int32_t m_maxHealth;
    Inventory m_inventory;
    std::weak_ptr<BaseItem> m_lastUsedItem;
    std::unique_ptr<IDamagePolicy> m_policy;
    Gold m_gold{};
    std::int32_t m_experience{ 0 };

public:
    Character(const std::string& name, std::int32_t health, std::int32_t maxHealth);
    ~Character() noexcept;

    Character(const Character&) = delete;
    Character(Character&&) = delete;
    Character& operator=(const Character&) = delete;
    Character& operator=(Character&&) = delete;

    [[nodiscard]] const std::string& GetName() const;
    [[nodiscard]] std::int32_t GetHealth() const;
    [[nodiscard]] std::int32_t GetMaxHealth() const;
    [[nodiscard]] Gold GetGold() const;
    [[nodiscard]] std::int32_t GetExperience() const;

    void AddGold(Gold amount);
    void AddExperience(std::int32_t points);

    void TakeDamage(std::int32_t damage);

    void SetDamagePolicy(std::unique_ptr<IDamagePolicy> policy);

    void AddItem(const std::shared_ptr<BaseItem>& item);
    void RemoveItem(const BaseItem* item);
    void UseItem(const std::shared_ptr<BaseItem>& item);

    [[nodiscard]] std::shared_ptr<BaseItem> FindItem(std::string_view name) const;
    [[nodiscard]] std::shared_ptr<BaseItem> FindItem(std::int32_t inventoryNumber) const;
    [[nodiscard]] Gold GetInventoryValue() const;

    void SortInventoryByName();
    [[nodiscard]] std::shared_ptr<BaseItem> FindMostExpensiveItem() const;
    std::size_t RemoveSoldItems();

    [[nodiscard]] std::shared_ptr<BaseItem> FindUsefulPotion() const;

    void ShowLastUsedItem() const;
    void ShowInventory() const;
    void ShowInfo() const;
};
