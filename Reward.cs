using System;

namespace Lab07
{
    internal abstract record Reward;

    internal sealed record GoldReward(Gold Amount) : Reward;

    internal sealed record ExperienceReward(int Points) : Reward;

    internal sealed record ItemReward(BaseItem Item) : Reward;

    internal static class Rewards
    {
        public static void Apply(Character hero, Reward reward)
        {
            switch (reward)
            {
                case GoldReward gold:
                    hero.AddGold(gold.Amount);
                    break;
                case ExperienceReward experience:
                    hero.AddExperience(experience.Points);
                    break;
                case ItemReward itemReward:
                    hero.AddItem(itemReward.Item);
                    break;
                default:
                    throw new ArgumentOutOfRangeException(nameof(reward));
            }
        }

        public static string Describe(Reward reward)
        {
            return reward switch
            {
                GoldReward gold => $"{gold.Amount}",
                ExperienceReward experience => $"{experience.Points} опыта",
                ItemReward itemReward => $"предмет {itemReward.Item.Name}",
                _ => throw new ArgumentOutOfRangeException(nameof(reward)),
            };
        }
    }
}
