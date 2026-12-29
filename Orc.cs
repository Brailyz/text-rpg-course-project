namespace TextRpg
{
    public sealed class Orc : Enemy
    {
        public Orc(string name, BaseItem? loot = null) : base(name, 50, 14, 30, loot) { }

        public override void Attack(Character target)
        {
            EnsureAlive();
            Hit(target, Damage, "бьёт дубиной");
        }
    }
}
