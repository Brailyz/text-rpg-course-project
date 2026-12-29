using System.Collections.Generic;
using System.Linq;

namespace TextRpg
{
    public sealed class Location : IDescribable
    {
        private readonly string _name;
        private bool _isOpen;
        private readonly List<Location> _neighbors = new();
        private readonly List<Enemy> _enemies = new();

        public List<NPC> NPCs { get; } = new();
        public List<BaseItem> Items { get; } = new();
        public IReadOnlyList<Location> Neighbors => _neighbors;

        public Location(string name, bool isOpen = true)
        {
            _name = name;
            _isOpen = isOpen;
        }

        public static void Connect(Location first, Location second)
        {
            first._neighbors.Add(second);
            second._neighbors.Add(first);
        }

        public bool CanEnterFrom(Location from) => _isOpen && from._neighbors.Contains(this);
        public void Open() => _isOpen = true;
        public void AddEnemy(Enemy enemy) => _enemies.Add(enemy);
        public List<Enemy> GetAliveEnemies() => _enemies.Where(e => e.IsAlive).ToList();
        public string Describe() => _isOpen ? _name : $"{_name} (путь закрыт)";
        public override string ToString() => Describe();
    }
}
