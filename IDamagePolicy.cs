using System;

namespace Lab06
{
    internal interface IDamagePolicy
    {
        string Name { get; }
        int Reduce(int damage);
    }
}
