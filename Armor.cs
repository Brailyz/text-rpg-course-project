using System;

namespace TextRpg
{
    public sealed class Armor : BaseItem
    {
        private readonly int _protection;

        public Armor(string name, int protection, int requiredExperience = 0)
            : base(name, requiredExperience) => _protection = protection;

        public override void Use(Hero hero) => hero.EquipArmor(this);
        public int Reduce(int damage) => Math.Max(0, damage - _protection);
        public override string Describe() => $"{Name} (броня, защита {_protection})";
    }
}
