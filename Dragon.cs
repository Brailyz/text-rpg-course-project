namespace TextRpg
{
    public sealed class Dragon : Enemy
    {
        private const int FlamePeriod = 3;
        private int _turnCounter;

        public Dragon(string name, BaseItem? loot = null) : base(name, 120, 16, 100, loot) { }

        public override void Attack(Character target)
        {
            EnsureAlive();
            if (++_turnCounter % FlamePeriod == 0)
            {
                Hit(target, Damage * 2, "извергает пламя");
            }
            else
            {
                Hit(target, Damage, "бьёт хвостом");
            }
        }
    }
}
