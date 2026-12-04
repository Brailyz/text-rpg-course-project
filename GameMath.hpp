#pragma once

#include <concepts>
#include <stdexcept>

template <typename T>
concept Numeric = (std::integral<T> || std::floating_point<T>) && !std::same_as<T, bool>;

template <Numeric T>
[[nodiscard]] double Percent(T part, T whole)
{
    if (whole == 0)
    {
        throw std::invalid_argument{ "Percent: whole must not be zero" };
    }

    return 100.0 * static_cast<double>(part) / static_cast<double>(whole);
}
