using System;

namespace Lab07
{
    internal enum PotionSize
    {
        Small,
        Medium,
        Large
    }

    internal static class PotionSizes
    {
        private static readonly int[] HealBySizeValues = { 10, 25, 50 };

        public static ReadOnlySpan<int> HealBySize => HealBySizeValues;

        public static int HealFor(PotionSize size)
        {
            return HealBySizeValues[(int)size];
        }

        public static int TotalHealing(ReadOnlySpan<int> amounts)
        {
            int sum = 0;

            foreach (int amount in amounts)
            {
                sum += amount;
            }

            return sum;
        }
    }
}
