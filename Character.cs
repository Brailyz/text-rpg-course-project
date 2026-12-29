using System;

namespace TextRpg
{
    public abstract class Character : IDescribable
    {
        public string Name { get; }
        public int Health { get; private set; }
        public int MaxHealth { get; private set; }
        public bool IsAlive => Health > 0;

        protected Character(string name, int maxHealth)
        {
            Name = name;
            Health = maxHealth;
            MaxHealth = maxHealth;
        }

        protected virtual int AbsorbDamage(int amount) => amount;

        protected void EnsureAlive()
        {
            if (!IsAlive)
            {
                throw new GameException($"{Name} не может действовать: персонаж мёртв.");
            }
        }

        protected void RaiseMaxHealth(int bonus)
        {
            MaxHealth += bonus;
            Health += bonus;
        }

        public int TakeDamage(int amount)
        {
            int dealt = Math.Clamp(AbsorbDamage(amount), 0, Health);
            Health -= dealt;
            return dealt;
        }

        public void Heal(int amount)
        {
            EnsureAlive();
            Health = Math.Min(MaxHealth, Health + Math.Max(0, amount));
        }

        public virtual string Describe() => $"{Name} [здоровье {Health}/{MaxHealth}]";
        public override string ToString() => Describe();
    }
}
