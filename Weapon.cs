namespace TextRpg
{
    public sealed class Weapon : BaseItem
    {
        private readonly int _damage;

        public Weapon(string name, int damage, int requiredExperience = 0)
            : base(name, requiredExperience) => _damage = damage;

        public override void Use(Hero hero) => hero.EquipWeapon(this);
        public int CalculateDamage(int baseDamage) => baseDamage + _damage;
        public override string Describe() => $"{Name} (оружие, урон +{_damage})";
    }
}
