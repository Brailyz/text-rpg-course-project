using System;

namespace Lab07
{
    internal interface ISellable
    {
        Gold Price { get; }
        bool IsSold { get; }
        void Sell(string buyer);
    }
}
