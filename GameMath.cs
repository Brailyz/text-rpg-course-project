using System;
using System.Numerics;

namespace Lab07
{
    internal static class GameMath
    {
        public static double Percent<T>(T part, T whole) where T : INumber<T>
        {
            if (whole == T.Zero)
            {
                throw new ArgumentException("Целое не может быть равно нулю.", nameof(whole));
            }

            return 100.0 * double.CreateChecked(part) / double.CreateChecked(whole);
        }
    }
}
