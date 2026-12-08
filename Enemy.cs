using System;

namespace Lab07
{
    internal class Enemy
    {
        private Func<int, int> _attackRule;

        public string Name { get; }

        public int Health { get; private set; }

        public bool IsAlive => Health > 0;

        public Func<int, int> AttackRule
        {
            get => _attackRule;
            set => _attackRule = value ?? throw new ArgumentNullException(nameof(value));
        }

        public Enemy(string name, int health, Func<int, int> attackRule)
        {
            if (health <= 0)
            {
                throw new InvalidHealthException(health, health);
            }

            Name = name;
            Health = health;
            AttackRule = attackRule;
        }

        public int Attack(int round)
        {
            if (!IsAlive)
            {
                throw new DeadCharacterException(Name);
            }

            return _attackRule(round);
        }

        public void TakeDamage(int damage)
        {
            if (damage < 0)
            {
                throw new InvalidDamageException(damage);
            }

            Health = Math.Max(0, Health - damage);

            Console.WriteLine($"{Name} получает урон: {damage}, здоровье {Health}.");
        }
    }
}
