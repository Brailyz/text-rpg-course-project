using System;
using System.Linq;
using System.Text;
using ItemList = System.Collections.Generic.List<Lab07.BaseItem>;

namespace Lab07
{
    internal class Inventory
    {
        private readonly Character _owner;
        private readonly ItemList _items;

        private static readonly Func<BaseItem, bool> IsUnsold = item => item is ISellable sellable && !sellable.IsSold;

        public Inventory(Character owner)
        {
            _owner = owner;
            _items = new ItemList();

            Console.WriteLine("Инвентарь создан.");
        }

        public void AddItem(BaseItem item)
        {
            if (item == null)
            {
                throw new ArgumentNullException(nameof(item), "Нельзя добавить пустой предмет.");
            }

            if (HasItem(item))
            {
                throw new DuplicateItemException(item.Name);
            }

            _items.Add(item);
            Console.WriteLine($"Предмет добавлен в инвентарь: {item.Name}");
        }

        public void RemoveItem(BaseItem item)
        {
            if (item == null)
            {
                throw new ArgumentNullException(nameof(item), "Нельзя удалить пустой предмет.");
            }

            if (!_items.Remove(item))
            {
                throw new ItemNotInInventoryException(item.Name);
            }

            Console.WriteLine($"Предмет {item.Name} удален из инвентаря.");
        }

        public void UseItem(BaseItem item)
        {
            if (item == null)
            {
                throw new ArgumentNullException(nameof(item), "Нельзя использовать пустой предмет.");
            }

            if (!HasItem(item))
            {
                throw new ItemNotInInventoryException(item.Name);
            }

            item.Use();
        }

        public BaseItem FindItem(string name)
        {
            return FindItemIf(item => item.Name == name);
        }

        public BaseItem FindItem(int inventoryNumber)
        {
            return FindItemIf(item => item.InventoryNumber == inventoryNumber);
        }

        public BaseItem FindItemIf(Predicate<BaseItem> predicate)
        {
            if (predicate == null)
            {
                throw new ArgumentNullException(nameof(predicate));
            }

            return _items.Find(predicate);
        }
        public ItemList GetUnsoldItems()
        {
            return _items.Where(IsUnsold).ToList();
        }

        public BaseItem FindMostExpensive()
        {
            return GetUnsoldItems().MaxBy(item => ((ISellable)item).Price);
        }
        public Gold GetSellableValue()
        {
            return _items
                .Where(IsUnsold)
                .Select(item => ((ISellable)item).Price)
                .Aggregate(Gold.Zero, (sum, price) => sum + price);
        }

        public void SortByName()
        {
            _items.Sort((left, right) =>
                string.Compare(left.Name, right.Name, StringComparison.CurrentCulture));
        }

        public int RemoveSoldItems()
        {
            return _items.RemoveAll(item => item is ISellable sellable && sellable.IsSold);
        }

        private bool HasItem(BaseItem item)
        {
            return _items.Contains(item);
        }

        public override string ToString()
        {
            var sb = new StringBuilder();
            sb.AppendLine($"Инвентарь персонажа {_owner.Name}. Предметов: {_items.Count}");

            foreach (BaseItem item in _items)
            {
                sb.AppendLine(item.ToString());
            }

            return sb.ToString();
        }
    }
}
