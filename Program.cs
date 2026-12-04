using System;

namespace Lab06
{
    internal static class Program
    {
        private static void Main()
        {
            using Logger logger = new Logger("Лабораторная работа 6");

            DemoOverloading(logger);
            DemoOperators(logger);
            DemoOutputAndAccess(logger);
            DemoGenericMethod(logger);
            DemoGenericClass(logger);
            DemoInventoryValue(logger);

            logger.Write($"Всего создано предметов: {BaseItem.GetCreatedCount()}");
        }

        private static void PrintSection(Logger logger, string title)
        {
            Console.WriteLine();
            logger.Write($"===== {title} =====");
        }

        private static void PrintFound(BaseItem item)
        {
            if (item is null)
            {
                Console.WriteLine("Не найдено.");
                return;
            }

            Console.WriteLine($"Найдено: {item}");
        }

        private static void DemoOverloading(Logger logger)
        {
            PrintSection(logger, "1. Перегрузка методов: FindItem");

            Character hero = new Character("Герой", 100, 100);
            Weapon sword = new Weapon("Рунный меч", "Клинок с рунами", 15, new ItemEffect("Огонь", 5));
            Potion potion = new Potion("Лечебное зелье", "Восстанавливает здоровье", 25, new ItemEffect("Лечение", 2));

            hero.AddItem(sword);
            hero.AddItem(potion);

            Console.WriteLine("-- по названию (версия со string):");
            PrintFound(hero.FindItem("Лечебное зелье"));

            Console.WriteLine("-- по инвентарному номеру (версия с int):");
            PrintFound(hero.FindItem(sword.InventoryNumber));

            Console.WriteLine("-- нет такого предмета:");
            PrintFound(hero.FindItem("Чешуя дракона"));
            PrintFound(hero.FindItem(1));
        }

        private static void DemoOperators(Logger logger)
        {
            PrintSection(logger, "2. Перегрузка операторов: Gold и предметы");

            Gold arrowPrice = new Gold(3);
            Gold swordPrice = new Gold(150);

            Gold total = arrowPrice * 20 + swordPrice;
            Console.WriteLine($"20 стрел + меч:  {total}");

            total += new Gold(15);
            Console.WriteLine($"после += 15:     {total}");

            Gold reward = new Gold(5);
            reward *= 4;
            Console.WriteLine($"5 золота *= 4:   {reward}");
            Console.WriteLine($"20 * стрела:     {20 * arrowPrice}");

            Console.WriteLine($"стрела < меч:    {arrowPrice < swordPrice}");
            Console.WriteLine($"стрела == 3:     {arrowPrice == new Gold(3)}");
            Console.WriteLine($"стрела != меч:   {arrowPrice != swordPrice}");
            Console.WriteLine($"итог >= меч:     {total >= swordPrice}");

            Console.WriteLine();
            Console.WriteLine("-- сравнение предметов (== поверх Equals, тип + название):");

            Weapon sword = new Weapon("Меч", "Стальной клинок", 15, new ItemEffect("Огонь", 5));
            Weapon bow = new Weapon("Лук", "Эльфийский лук", 10, new ItemEffect("Ветер", 3));
            Potion sameNamePotion = new Potion("Меч", "Странное название для зелья", 5, new ItemEffect("Лечение", 1));
            BaseItem copy = sword.Clone();

            Console.WriteLine($"меч == его копия:        {sword == copy}");
            Console.WriteLine($"ReferenceEquals:         {ReferenceEquals(sword, copy)}");
            Console.WriteLine($"хеш-коды совпадают:      {sword.GetHashCode() == copy.GetHashCode()}");
            Console.WriteLine($"меч == лук:              {sword == bow}");
            Console.WriteLine($"меч == зелье 'Меч':      {sword == sameNamePotion}");
            Console.WriteLine($"меч != лук:              {sword != bow}");
        }

        private static void DemoOutputAndAccess(Logger logger)
        {
            PrintSection(logger, "3. ToString вместо operator<< и internal вместо friend");

            Console.WriteLine($"Цена: {new Gold(250)}");

            Gold price = new Gold(250);
            Console.WriteLine($"Amount доступен внутри сборки: {price.Amount}");

            BaseItem[] items =
            {
                new Weapon("Лук", "Эльфийский лук", 10, new ItemEffect("Ветер", 3)),
                new Potion("Зелье маны", "Синее и горькое", 10, new ItemEffect("Фокус", 1)),
                new QuestItem("Золотой ключ", "Открывает ворота замка")
            };

            Console.WriteLine();
            Console.WriteLine("-- через BaseItem:");
            foreach (BaseItem item in items)
            {
                Console.WriteLine(item);
            }
        }

        private static void DemoGenericMethod(Logger logger)
        {
            PrintSection(logger, "4. Обобщённый метод с ограничением: Percent");

            Character hero = new Character("Герой", 100, 100);
            hero.Policy = new LightArmor();
            hero.TakeDamage(30);

            Console.WriteLine($"Здоровье: {GameMath.Percent(hero.Health, hero.MaxHealth)}%");

            Console.WriteLine($"Опыт до следующего уровня: {GameMath.Percent(37.5, 150.0)}%");

            Console.WriteLine($"Явный тип: {GameMath.Percent<double>(3, 12.0)}%");

            try
            {
                Console.WriteLine(GameMath.Percent(5, 0));
            }
            catch (ArgumentException e)
            {
                Console.WriteLine($"Ошибка: {e.Message}");
            }
        }

        private static void DemoGenericClass(Logger logger)
        {
            PrintSection(logger, "5. Обобщённый класс с ограничением: Shop<T>");

            Shop<Weapon> smithy = new Shop<Weapon>("Кузница");
            smithy.Add(new Weapon("Лук", "Эльфийский лук", 10, new ItemEffect("Ветер", 3)));
            smithy.Add(new Weapon("Топор", "Тяжёлый топор", 20, new ItemEffect("Лёд", 4)));

            Shop<Potion> alchemist = new Shop<Potion>("Алхимик");
            alchemist.Add(new Potion("Зелье маны", "Синее и горькое", 10, new ItemEffect("Фокус", 1)));
            alchemist.Add(new Potion("Эликсир", "Светящаяся жидкость", 30, new ItemEffect("Регенерация", 3)));

            smithy[0].SetEffectPower(6);
            Console.WriteLine($"Сила эффекта первого товара кузницы: {smithy[0].Effect.Power}");

            smithy.SellAt(0, "Герой");
            Console.WriteLine($"{smithy.Name}: не продано {smithy.CountUnsold()} из {smithy.Count}, стоимость остатка {smithy.GetStockValue()}");
            Console.WriteLine($"{alchemist.Name}: не продано {alchemist.CountUnsold()} из {alchemist.Count}, стоимость остатка {alchemist.GetStockValue()}");

            Shop<ISellable> market = new Shop<ISellable>("Рынок");
            market.TakeAll(smithy);
            market.TakeAll(alchemist);

            Console.WriteLine($"Рынок: {market.Count} товаров, кузница {smithy.Count}, алхимик {alchemist.Count}");
            Console.WriteLine($"Стоимость остатка рынка: {market.GetStockValue()}");
        }

        private static void DemoInventoryValue(Logger logger)
        {
            PrintSection(logger, "6. Стоимость предметов инвентаря");

            Character hero = new Character("Герой", 100, 100);
            hero.AddItem(new Weapon("Меч героя", "Простой, но надёжный", 14, new ItemEffect("Нет", 0)));
            hero.AddItem(new Potion("Малое зелье", "Пахнет ягодами", 15, new ItemEffect("Лечение", 1)));
            hero.AddItem(new QuestItem("Золотой ключ", "Открывает ворота замка"));

            Console.WriteLine($"Стоимость продаваемых предметов: {hero.GetInventoryValue()}");
            Console.Write(hero.GetInventoryInfo());
        }
    }
}
