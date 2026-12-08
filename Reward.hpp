#pragma once

#include "BaseItem.hpp"
#include "Character.hpp"
#include "Gold.hpp"

#include <cstdint>
#include <memory>
#include <string>
#include <variant>

struct GoldReward
{
    Gold amount{};
};

struct ExperienceReward
{
    std::int32_t points{ 0 };
};

struct ItemReward
{
    std::shared_ptr<BaseItem> item{};
};

using Reward = std::variant<GoldReward, ExperienceReward, ItemReward>;

void ApplyReward(Character& hero, const Reward& reward);
[[nodiscard]] std::string DescribeReward(const Reward& reward);
