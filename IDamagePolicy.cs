using System;

namespace Lab07
{
    internal interface IDamagePolicy
    {
        string Name { get; }
        int Reduce(int damage);
    }
}
