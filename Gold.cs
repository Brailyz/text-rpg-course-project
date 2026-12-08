using System;

namespace Lab07
{
    internal readonly struct Gold : IEquatable<Gold>, IComparable<Gold>
    {
        public static readonly Gold Zero = new Gold(0);

        internal int Amount { get; }

        public Gold(int amount)
        {
            Amount = amount;
        }

        public static Gold operator +(Gold left, Gold right)
        {
            return new Gold(left.Amount + right.Amount);
        }

        public static Gold operator *(Gold price, int count)
        {
            return new Gold(price.Amount * count);
        }

        public static Gold operator *(int count, Gold price)
        {
            return price * count;
        }

        public static bool operator ==(Gold left, Gold right)
        {
            return left.Amount == right.Amount;
        }

        public static bool operator !=(Gold left, Gold right)
        {
            return !(left == right);
        }

        public static bool operator <(Gold left, Gold right)
        {
            return left.Amount < right.Amount;
        }

        public static bool operator >(Gold left, Gold right)
        {
            return left.Amount > right.Amount;
        }

        public static bool operator <=(Gold left, Gold right)
        {
            return left.Amount <= right.Amount;
        }

        public static bool operator >=(Gold left, Gold right)
        {
            return left.Amount >= right.Amount;
        }

        public bool Equals(Gold other)
        {
            return this == other;
        }

        public override bool Equals(object obj)
        {
            return obj is Gold other && Equals(other);
        }

        public override int GetHashCode()
        {
            return Amount.GetHashCode();
        }

        public int CompareTo(Gold other)
        {
            return Amount.CompareTo(other.Amount);
        }

        public override string ToString()
        {
            return $"{Amount} золота";
        }
    }
}