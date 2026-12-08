#include "Inventory.hpp"

#include "Character.hpp"
#include "GameExceptions.hpp"
#include "ISellable.hpp"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <numeric>
#include <ranges>
#include <stdexcept>

namespace
{
    [[nodiscard]] const ISellable* AsSellable(const std::shared_ptr<BaseItem>& item)
    {
        return dynamic_cast<const ISellable*>(item.get());
    }

    const auto isUnsold = [](const std::shared_ptr<BaseItem>& item) {
        const auto* sellable = AsSellable(item);
        return sellable != nullptr && !sellable->IsSold();
        };
}

Inventory::Inventory(const Character& owner)
    : m_owner{ owner }
{
    std::cout << "Inventory has been created\n";
}

Inventory::~Inventory() noexcept
{
    std::cout << "Destroying inventory...\n";
}

void Inventory::AddItem(const std::shared_ptr<BaseItem>& item)
{
    if (item == nullptr)
    {
        throw std::invalid_argument{ "Can't add empty item" };
    }

    if (HasItem(item.get()))
    {
        throw DuplicateItemException{ item->GetName() };
    }

    m_items.push_back(item);

    std::cout << "The item has been added to your inventory: " << item->GetName() << '\n';
}

void Inventory::RemoveItem(const BaseItem* item)
{
    if (item == nullptr)
    {
        throw std::invalid_argument{ "Can't remove empty item" };
    }

    const auto found = std::ranges::find_if(m_items, [item](const auto& owned) {
        return owned.get() == item;
        });

    if (found == m_items.end())
    {
        throw ItemNotInInventoryException{ item->GetName() };
    }

    m_items.erase(found);

    std::cout << "The item has been removed from the inventory.\n";
}

void Inventory::UseItem(const BaseItem* item) const
{
    if (item == nullptr)
    {
        throw std::invalid_argument{ "Can't use empty item" };
    }

    if (!HasItem(item))
    {
        throw ItemNotInInventoryException{ item->GetName() };
    }

    item->Use();
}

void Inventory::ShowItems() const
{
    std::cout << m_owner.GetName() << "'s inventory, items: " << m_items.size() << '\n';

    for (const auto& item : m_items)
    {
        std::cout << *item << '\n';
    }
}

bool Inventory::HasItem(const BaseItem* item) const
{
    if (item == nullptr)
    {
        return false;
    }

    return std::ranges::any_of(m_items, [item](const auto& owned) {
        return owned.get() == item;
        });
}

std::shared_ptr<BaseItem> Inventory::FindItem(std::string_view name) const
{
    return FindItemIf([name](const BaseItem& item) {
        return item.GetName() == name;
        });
}

std::shared_ptr<BaseItem> Inventory::FindItem(std::int32_t inventoryNumber) const
{
    return FindItemIf([inventoryNumber](const BaseItem& item) {
        return item.GetInventoryNumber() == inventoryNumber;
        });
}

std::vector<std::shared_ptr<BaseItem>> Inventory::GetUnsoldItems() const
{
    std::vector<std::shared_ptr<BaseItem>> unsold;
    std::ranges::copy_if(m_items, std::back_inserter(unsold), isUnsold);
    return unsold;
}

std::shared_ptr<BaseItem> Inventory::FindMostExpensive() const
{
    const auto unsold = GetUnsoldItems();

    const auto best = std::ranges::max_element(unsold, [](const auto& left, const auto& right) {
        return AsSellable(left)->GetPrice() < AsSellable(right)->GetPrice();
        });

    if (best == unsold.end())
    {
        return nullptr;
    }

    return *best;
}

Gold Inventory::GetSellableValue() const
{
    const auto priceOf = [](const std::shared_ptr<BaseItem>& item) {
        return AsSellable(item)->GetPrice();
        };

    auto prices = m_items | std::views::filter(isUnsold) | std::views::transform(priceOf);

    return std::accumulate(prices.begin(), prices.end(), Gold{});
}

void Inventory::SortByName()
{
    std::ranges::sort(m_items, [](const auto& left, const auto& right) {
        return *left < *right;
        });
}

std::size_t Inventory::RemoveSoldItems()
{
    return std::erase_if(m_items, [](const auto& item) {
        const auto* sellable = AsSellable(item);
        return sellable != nullptr && sellable->IsSold();
        });
}
