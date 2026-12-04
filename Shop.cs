using System;
using System.Collections.Generic;

namespace Lab06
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
            int count = 0;

            foreach (T item in _items)
            {
                if (!item.IsSold)
                {
                    count++;
                }
            }

            return count;
        }

        public Gold GetStockValue()
        {
            Gold total = Gold.Zero;

            foreach (T item in _items)
            {
                if (!item.IsSold)
                {
                    total += item.Price;
                }
            }

            return total;
        }

        public void SellAt(int index, string buyer)
        {
            _items[index].Sell(buyer);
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

            foreach (U item in other.ReleaseAll())
            {
                _items.Add(item);
            }
        }
    }
}
