using System.Collections.Generic;

namespace TextRpg
{
    public sealed class Inventory
    {
        private readonly List<BaseItem> _items = new();

        public IReadOnlyList<BaseItem> Items => _items;
        public void Add(BaseItem item) => _items.Add(item);
        public void Remove(BaseItem item) => _items.Remove(item);
        public bool Contains(BaseItem item) => _items.Contains(item);
    }
}
