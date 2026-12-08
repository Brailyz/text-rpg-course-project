#include "Reward.hpp"

#include "Overloaded.hpp"

#include <sstream>

void ApplyReward(Character& hero, const Reward& reward)
{
    std::visit(Overloaded{
        [&hero](const GoldReward& gold) {
            hero.AddGold(gold.amount);
        },
        [&hero](const ExperienceReward& experience) {
            hero.AddExperience(experience.points);
        },
        [&hero](const ItemReward& itemReward) {
            hero.AddItem(itemReward.item);
        },
        }, reward);
}

std::string DescribeReward(const Reward& reward)
{
    std::ostringstream out;

    std::visit(Overloaded{
        [&out](const GoldReward& gold) {
            out << gold.amount;
        },
        [&out](const ExperienceReward& experience) {
            out << experience.points << " experience";
        },
        [&out](const ItemReward& itemReward) {
            out << "item " << (itemReward.item != nullptr ? itemReward.item->GetName() : "none");
        },
        }, reward);

    return out.str();
}
