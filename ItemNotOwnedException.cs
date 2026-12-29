using System;

namespace TextRpg
{
    public sealed class ItemNotOwnedException : GameException
    {
        public ItemNotOwnedException() : base("У героя нет этого предмета.") { }
    }
}
