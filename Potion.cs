using System;

namespace TextRpg
{
    public sealed class Potion : BaseItem
    {
        private readonly int _healAmount;
        private bool _isUsed;

        public override bool IsConsumed => _isUsed;

        public Potion(string name, int healAmount) : base(name) => _healAmount = healAmount;

        public override void Use(Hero hero)
        {
            if (_isUsed)
            {
                throw new GameException("Зелье уже израсходовано.");
            }
            hero.Heal(_healAmount);
            _isUsed = true;
        }

        public override string Describe() => $"{Name} (зелье, лечит {_healAmount})";
    }
}
