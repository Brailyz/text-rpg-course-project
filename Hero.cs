using System;
using System.Collections.Generic;

namespace TextRpg
{
    public sealed class Hero : Character
    {
        private const int ExperiencePerLevel = 50;
        private int _baseDamage = 8;
        private int _level = 1;
        private readonly List<Quest> _quests = new();
        private Weapon? _weapon;
        private Armor? _armor;

        public int Experience { get; private set; }
        public bool IsDefending { get; set; }
        public Inventory Inventory { get; } = new();
        public IReadOnlyList<Quest> Quests => _quests;

        public Hero(string name) : base(name, 100) { }

        protected override int AbsorbDamage(int amount)
        {
            int afterArmor = _armor?.Reduce(amount) ?? amount;
            return IsDefending ? afterArmor / 2 : afterArmor;
        }

        public void Attack(Character target, int multiplier = 1)
        {
            EnsureAlive();
            if (!target.IsAlive)
            {
                throw new GameException("Противник уже побеждён.");
            }
            int damage = multiplier * (_weapon?.CalculateDamage(_baseDamage) ?? _baseDamage);
            Console.WriteLine($"{Name} атакует: {target.Name} теряет {target.TakeDamage(damage)} здоровья.");
        }

        public void Use(BaseItem item)
        {
            EnsureAlive();
            CheckOwned(item);
            item.Use(this);
            if (item.IsConsumed)
            {
                Inventory.Remove(item);
            }
        }

        private void CheckOwned(BaseItem item)
        {
            if (!Inventory.Contains(item))
            {
                throw new ItemNotOwnedException();
            }
        }

        private void CheckEquipment(BaseItem item)
        {
            CheckOwned(item);
            if (!item.CanBeUsedBy(Experience))
            {
                throw new RequirementException(item.Name, item.RequiredExperience);
            }
        }

        public void EquipWeapon(Weapon weapon)
        {
            CheckEquipment(weapon);
            _weapon = weapon;
        }

        public void EquipArmor(Armor armor)
        {
            CheckEquipment(armor);
            _armor = armor;
        }

        public void GainExperience(int points)
        {
            Experience += points;
            Console.WriteLine($"Получено опыта: {points}.");
            while (Experience >= _level * ExperiencePerLevel)
            {
                _level++;
                RaiseMaxHealth(20);
                _baseDamage += 3;
                Console.WriteLine($"Новый уровень: {_level}! Здоровье +20, урон +3.");
            }
        }

        public void ReceiveItem(BaseItem item)
        {
            Console.WriteLine($"Получен предмет: {item}");
            Inventory.Add(item);
        }

        public void AcceptQuest(Quest quest)
        {
            EnsureAlive();
            quest.Accept();
            _quests.Add(quest);
        }

        public void FailActiveQuests() => _quests.ForEach(quest => quest.Fail());

        public override string Describe() =>
            $"{base.Describe()}, уровень {_level}, опыт {Experience}\n" +
            $"Оружие: {_weapon?.Name ?? "нет"}, броня: {_armor?.Name ?? "нет"}";
    }
}
