#pragma once

#include <compare>
#include <cstdint>
#include <ostream>

class Gold
{
private:
    std::int32_t m_amount{ 0 };

public:
    Gold() = default;

    explicit Gold(std::int32_t amount)
        : m_amount{ amount }
    {
    }

    Gold& operator+=(Gold other)
    {
        m_amount += other.m_amount;
        return *this;
    }

    Gold& operator*=(std::int32_t count)
    {
        m_amount *= count;
        return *this;
    }

    friend Gold operator+(Gold left, Gold right)
    {
        left += right;
        return left;
    }

    friend Gold operator*(Gold price, std::int32_t count)
    {
        price *= count;
        return price;
    }

    friend Gold operator*(std::int32_t count, Gold price)
    {
        return price * count;
    }

    auto operator<=>(const Gold&) const = default;

    friend std::ostream& operator<<(std::ostream& out, Gold gold)
    {
        return out << gold.m_amount << " gold";
    }
};
