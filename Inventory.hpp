#pragma once

#include "BaseItem.hpp"
#include "Gold.hpp"

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string_view>
#include <vector>

class Character;

class Inventory
{
private:
    const Character& m_owner;
    std::vector<std::shared_ptr<BaseItem>> m_items;

public:
    explicit Inventory(const Character& owner);
    ~Inventory() noexcept;

    Inventory(const Inventory&) = delete;
    Inventory(Inventory&&) = delete;
    Inventory& operator=(const Inventory&) = delete;
    Inventory& operator=(Inventory&&) = delete;

    void AddItem(const std::shared_ptr<BaseItem>& item);

    void RemoveItem(const BaseItem* item);
    void UseItem(const BaseItem* item) const;

    void ShowItems() const;
    [[nodiscard]] bool HasItem(const BaseItem* item) const;

    [[nodiscard]] std::shared_ptr<BaseItem> FindItem(std::string_view name) const;
    [[nodiscard]] std::shared_ptr<BaseItem> FindItem(std::int32_t inventoryNumber) const;

    template <typename Predicate> requires std::predicate<Predicate&, const BaseItem&>
    [[nodiscard]] std::shared_ptr<BaseItem> FindItemIf(Predicate predicate) const
    {
        const auto found = std::ranges::find_if(m_items, [&predicate](const auto& item) {
            return predicate(*item);
            });

        if (found == m_items.end())
        {
            return nullptr;
        }

        return *found;
    }

    [[nodiscard]] std::vector<std::shared_ptr<BaseItem>> GetUnsoldItems() const;
    [[nodiscard]] std::shared_ptr<BaseItem> FindMostExpensive() const;

    [[nodiscard]] Gold GetSellableValue() const;

    void SortByName();
    std::size_t RemoveSoldItems();
};
