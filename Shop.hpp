#pragma once

#include "Gold.hpp"
#include "ISellable.hpp"

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <memory>
#include <numeric>
#include <ranges>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

template <typename T> requires std::derived_from<T, ISellable>
class Shop
{
private:
    std::string m_name;
    std::vector<std::unique_ptr<T>> m_items{};

public:
    explicit Shop(std::string_view name)
        : m_name{ name }
    {
        std::cout << "Shop has been created: " << m_name << '\n';
    }

    ~Shop() noexcept
    {
        std::cout << "Destroying shop: " << m_name << '\n';
    }

    Shop(const Shop&) = delete;
    Shop(Shop&&) = delete;
    Shop& operator=(const Shop&) = delete;
    Shop& operator=(Shop&&) = delete;

    [[nodiscard]] const std::string& GetName() const
    {
        return m_name;
    }

    [[nodiscard]] std::size_t Size() const
    {
        return m_items.size();
    }

    void Add(std::unique_ptr<T> item)
    {
        if (item == nullptr)
        {
            throw std::invalid_argument{ "Can't add empty item to the shop" };
        }

        m_items.push_back(std::move(item));
    }

    T& operator[](std::size_t index)
    {
        return *m_items.at(index);
    }

    [[nodiscard]] std::size_t CountUnsold() const
    {
        return static_cast<std::size_t>(std::ranges::count_if(m_items, [](const auto& item) {
            return !item->IsSold();
            }));
    }

    [[nodiscard]] Gold GetStockValue() const
    {
        auto prices = m_items
            | std::views::filter([](const auto& item) { return !item->IsSold(); })
            | std::views::transform([](const auto& item) { return item->GetPrice(); });

        return std::accumulate(prices.begin(), prices.end(), Gold{});
    }

    void SellAt(std::size_t index, std::string_view buyer)
    {
        m_items.at(index)->Sell(buyer);
    }

    void SortByPrice()
    {
        std::ranges::sort(m_items, [](const auto& left, const auto& right) {
            return left->GetPrice() < right->GetPrice();
            });
    }

    [[nodiscard]] const T* FindCheapest() const
    {
        auto unsold = m_items | std::views::filter([](const auto& item) { return !item->IsSold(); });

        const auto cheapest = std::ranges::min_element(unsold, [](const auto& left, const auto& right) {
            return left->GetPrice() < right->GetPrice();
            });

        return cheapest == unsold.end() ? nullptr : cheapest->get();
    }

    [[nodiscard]] const T* FindMostExpensive() const
    {
        auto unsold = m_items | std::views::filter([](const auto& item) { return !item->IsSold(); });

        const auto priciest = std::ranges::max_element(unsold, [](const auto& left, const auto& right) {
            return left->GetPrice() < right->GetPrice();
            });

        return priciest == unsold.end() ? nullptr : priciest->get();
    }

    std::size_t RemoveSold()
    {
        const auto removed = std::ranges::remove_if(m_items, [](const auto& item) {
            return item->IsSold();
            });

        const auto count = static_cast<std::size_t>(std::ranges::distance(removed));
        m_items.erase(removed.begin(), removed.end());
        return count;
    }

    std::vector<std::unique_ptr<T>> ReleaseAll()
    {
        return std::exchange(m_items, {});
    }

    template <typename U> requires std::derived_from<U, T>
    void TakeAll(Shop<U>& other)
    {
        if (static_cast<const void*>(&other) == static_cast<const void*>(this))
        {
            return;
        }

        std::ranges::move(other.ReleaseAll(), std::back_inserter(m_items));
    }
};
