using System;

namespace TextRpg
{
    public sealed class Reward
    {
        private readonly int _experience;
        private readonly BaseItem? _item;
        private bool _isGranted;

        public Reward(int experience, BaseItem? item = null)
        {
            _experience = experience;
            _item = item;
        }

        public void Apply(Hero hero)
        {
            if (_isGranted)
            {
                throw new GameException("Награда уже выдана.");
            }
            hero.GainExperience(_experience);
            if (_item is not null)
            {
                hero.ReceiveItem(_item);
            }
            _isGranted = true;
        }
    }
}
