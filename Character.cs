using System;

namespace Lab06
{
    internal class Character
    {
        private readonly Inventory _inventory;
        private IDamagePolicy _policy = new NoProtection();

        public string Name { get; }

        public int MaxHealth { get; }

        public int Health { get; private set; }

        public IDamagePolicy Policy
        {
            get => _policy;
            set => _policy = value ?? throw new ArgumentNullException(nameof(value));
        }

        public Character(string name, int health, int maxHealth)
        {
            if (maxHealth <= 0 || health <= 0 || health > maxHealth)
            {
                throw new InvalidHealthException(health, maxHealth);
            }

            Name = name;
            MaxHealth = maxHealth;
            Health = health;

            Console.WriteLine($"Персонаж {Name} создан.");
            _inventory = new Inventory(this);
        }

        public void TakeDamage(int damage)
        {
            if (damage < 0)
            {
                throw new InvalidDamageException(damage);
            }

            int realDamage = _policy.Reduce(damage);
            Health = Math.Max(0, Health - realDamage);

            Console.WriteLine($"{Name} получает урон: {damage} -> {realDamage} ({_policy.Name}), здоровье {Health}.");
        }

        public void AddItem(BaseItem item)
        {
            _inventory.AddItem(item);
        }

        public void RemoveItem(BaseItem item)
        {
            _inventory.RemoveItem(item);
        }

        public void UseItem(BaseItem item)
        {
            _inventory.UseItem(item);
        }

        public BaseItem FindItem(string name)
        {
            return _inventory.FindItem(name);
        }

        public BaseItem FindItem(int inventoryNumber)
        {
            return _inventory.FindItem(inventoryNumber);
        }

        public Gold GetInventoryValue()
        {
            return _inventory.GetSellableValue();
        }

        public override string ToString()
        {
            return $"Персонаж: {Name}, Здоровье: {Health}/{MaxHealth}";
        }

        public string GetInventoryInfo()
        {
            return _inventory.ToString();
        }
    }
}
