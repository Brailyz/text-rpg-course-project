#pragma once

#include "Gold.hpp"
#include "ISellable.hpp"

#include <concepts>
#include <cstdint>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

template <typename T> requires std::derived_from<T, ISellable>
class Shop
{
private:
    std::string m_name;
    std::unique_ptr<std::unique_ptr<T>[]> m_items;
    std::int32_t m_size;
    std::int32_t m_capacity;

    void Resize()
    {
        const auto newCapacity = m_capacity * 2;
        auto newItems = std::make_unique<std::unique_ptr<T>[]>(newCapacity);

        for (std::int32_t i = 0; i < m_size; ++i)
        {
            newItems[i] = std::move(m_items[i]);
        }

        m_items = std::move(newItems);
        m_capacity = newCapacity;
    }

    void CheckIndex(std::int32_t index) const
    {
        if (index < 0 || index >= m_size)
        {
            throw std::out_of_range{ "Shop: index is out of range" };
        }
    }

public:
    explicit Shop(std::string_view name)
        : m_name{ name }
        , m_items{ std::make_unique<std::unique_ptr<T>[]>(2) }
        , m_size{ 0 }
        , m_capacity{ 2 }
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

    [[nodiscard]] std::int32_t Size() const
    {
        return m_size;
    }

    void Add(std::unique_ptr<T> item)
    {
        if (item == nullptr)
        {
            throw std::invalid_argument{ "Can't add empty item to the shop" };
        }

        if (m_size >= m_capacity)
        {
            Resize();
        }

        m_items[m_size] = std::move(item);
        ++m_size;
    }

    T& operator[](std::int32_t index)
    {
        CheckIndex(index);
        return *m_items[index];
    }

    [[nodiscard]] std::unique_ptr<T> ExtractAt(std::int32_t index)
    {
        CheckIndex(index);

        auto item = std::move(m_items[index]);

        for (std::int32_t i = index; i < m_size - 1; ++i)
        {
            m_items[i] = std::move(m_items[i + 1]);
        }

        --m_size;
        return item;
    }

    [[nodiscard]] std::int32_t CountUnsold() const
    {
        std::int32_t count = 0;

        for (std::int32_t i = 0; i < m_size; ++i)
        {
            if (!m_items[i]->IsSold())
            {
                ++count;
            }
        }

        return count;
    }

    [[nodiscard]] Gold GetStockValue() const
    {
        Gold total;

        for (std::int32_t i = 0; i < m_size; ++i)
        {
            if (!m_items[i]->IsSold())
            {
                total += m_items[i]->GetPrice();
            }
        }

        return total;
    }

    void SellAt(std::int32_t index, std::string_view buyer)
    {
        CheckIndex(index);
        m_items[index]->Sell(buyer);
    }

    // шаблонный метод: свой параметр U, помимо T
    template <typename U> requires std::derived_from<U, T>
    void TakeAll(Shop<U>& other)
    {
        if (static_cast<const void*>(&other) == static_cast<const void*>(this))
        {
            return;
        }

        while (other.Size() > 0)
        {
            Add(other.ExtractAt(0));
        }
    }
};
