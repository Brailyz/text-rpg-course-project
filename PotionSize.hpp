#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>

enum class PotionSize
{
    eSmall,
    eMedium,
    eLarge,
};

inline constexpr std::array<std::int32_t, 3> HEAL_BY_SIZE{ 10, 25, 50 };

[[nodiscard]] constexpr std::int32_t HealFor(PotionSize size)
{
    return HEAL_BY_SIZE[static_cast<std::size_t>(size)];
}

[[nodiscard]] inline std::int32_t TotalHealing(std::span<const std::int32_t> amounts)
{
    return std::accumulate(amounts.begin(), amounts.end(), 0);
}
