using System;
using System.Collections.Generic;
using System.Linq;

namespace Lab07
{
    internal class Shop<T> where T : ISellable
    {
        private readonly List<T> _items = new List<T>();

        public string Name { get; }

        public int Count => _items.Count;

        public T this[int index] => _items[index];

        public Shop(string name)
        {
            Name = name;

            Console.WriteLine($"Лавка создана: {Name}.");
        }

        public void Add(T item)
        {
            if (item == null)
            {
                throw new ArgumentNullException(nameof(item), "Нельзя добавить пустой товар.");
            }

            _items.Add(item);
        }

        public int CountUnsold()
        {
            return _items.Count(item => !item.IsSold);
        }

        public Gold GetStockValue()
        {
            return _items
                .Where(item => !item.IsSold)
                .Select(item => item.Price)
                .Aggregate(Gold.Zero, (sum, price) => sum + price);
        }

        public void SellAt(int index, string buyer)
        {
            _items[index].Sell(buyer);
        }

        public void SortByPrice()
        {
            _items.Sort((left, right) => left.Price.CompareTo(right.Price));
        }

        public T FindCheapest()
        {
            return _items.Where(item => !item.IsSold).MinBy(item => item.Price);
        }

        public T FindMostExpensive()
        {
            return _items.Where(item => !item.IsSold).MaxBy(item => item.Price);
        }
        public int RemoveSold()
        {
            return _items.RemoveAll(item => item.IsSold);
        }

        public List<T> ReleaseAll()
        {
            var released = new List<T>(_items);
            _items.Clear();
            return released;
        }

        public void TakeAll<U>(Shop<U> other) where U : T
        {
            if (ReferenceEquals(this, other))
            {
                return;
            }

            _items.AddRange(other.ReleaseAll().Cast<T>());
        }
    }
}
