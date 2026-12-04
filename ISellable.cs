using System;

namespace Lab06
{
    internal interface ISellable
    {
        Gold Price { get; }
        bool IsSold { get; }
        void Sell(string buyer);
    }
}
