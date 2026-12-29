using System;

namespace TextRpg
{
    public abstract class Enemy : Character
    {
        private readonly int _experienceReward;
        private BaseItem? _loot;
        protected int Damage { get; }

        protected Enemy(string name, int maxHealth, int damage, int experienceReward, BaseItem? loot)
            : base(name, maxHealth)
        {
            Damage = damage;
            _experienceReward = experienceReward;
            _loot = loot;
        }

        public abstract void Attack(Character target);

        protected void Hit(Character target, int damage, string action) =>
            Console.WriteLine($"{Name} {action}: {target.Name} теряет {target.TakeDamage(damage)} здоровья.");

        public void GiveReward(Hero hero)
        {
            if (IsAlive)
            {
                throw new GameException("Противник ещё не побеждён.");
            }
            hero.GainExperience(_experienceReward);
            if (_loot is not null)
            {
                hero.ReceiveItem(_loot);
                _loot = null;
            }
        }
    }
}
