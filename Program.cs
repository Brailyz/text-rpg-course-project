using System;
using System.Collections.Generic;
using System.Linq;

namespace Lab07
{
    internal static class Program
    {
        private static void Main()
        {
            using Logger logger = new Logger("Лабораторная работа 7");

            DemoContainers(logger);
            DemoItemAlgorithms(logger);
            DemoEnemyAlgorithms(logger);
            DemoVariant(logger);
            DemoCapture(logger);
            DemoFunctionField(logger);
            DemoGenericMethod(logger);

            logger.Write($"Всего создано предметов: {BaseItem.GetCreatedCount()}");
        }

        private static void PrintSection(Logger logger, string title)
        {
            Console.WriteLine();
            logger.Write($"===== {title} =====");
        }

        private static void PrintAll<T>(IEnumerable<T> items)
        {
            Console.WriteLine(string.Join("; ", items));
        }

        private static void DemoContainers(Logger logger)
        {
            PrintSection(logger, "1. Контейнеры: List, массив, Span, LinkedList, SortedDictionary");

            List<BaseItem> loot = new List<BaseItem>
            {
                new Weapon("Лук", "Эльфийский лук", 10, new ItemEffect("Ветер", 3)),
                new Potion("Малое зелье", "Пахнет ягодами", PotionSizes.HealFor(PotionSize.Small), new ItemEffect("Лечение", 1)),
                new QuestItem("Золотой ключ", "Открывает ворота замка")
            };

            Console.WriteLine($"-- List<BaseItem>, предметов: {loot.Count}");
            foreach (BaseItem item in loot)
            {
                Console.WriteLine(item);
            }

            Console.WriteLine();
            Console.WriteLine("-- массив: лечение по размеру зелья");
            Console.WriteLine($"малое {PotionSizes.HealFor(PotionSize.Small)}, " +
                $"среднее {PotionSizes.HealFor(PotionSize.Medium)}, " +
                $"большое {PotionSizes.HealFor(PotionSize.Large)}");

            int[] found = { 10, 10 };
            Console.WriteLine();
            Console.WriteLine("-- ReadOnlySpan:");
            Console.WriteLine($"все размеры:          {PotionSizes.TotalHealing(PotionSizes.HealBySize)}");
            Console.WriteLine($"два зелья (массив):   {PotionSizes.TotalHealing(found)}");
            Console.WriteLine($"два меньших (Slice):  {PotionSizes.TotalHealing(PotionSizes.HealBySize.Slice(0, 2))}");

            LinkedList<string> turnOrder = new LinkedList<string>(new[] { "Герой", "Гоблин", "Волк" });
            turnOrder.AddBefore(turnOrder.Find("Волк"), "Лучник");

            Console.WriteLine();
            Console.WriteLine("-- LinkedList: очередь ходов");
            PrintAll(turnOrder);

            SortedDictionary<string, Reward> rewards = new SortedDictionary<string, Reward>
            {
                { "Волк", new ExperienceReward(40) },
                { "Гоблин", new GoldReward(new Gold(25)) },
                { "Тролль", new ItemReward(new Potion("Кровь тролля", "Густая и тёплая",
                    PotionSizes.HealFor(PotionSize.Large), new ItemEffect("Регенерация", 3))) }
            };

            Console.WriteLine();
            Console.WriteLine("-- SortedDictionary: награда по имени противника");
            foreach (var (enemyName, reward) in rewards)
            {
                Console.WriteLine($"{enemyName}: {Rewards.Describe(reward)}");
            }

            Console.WriteLine($"награда за Волка есть: {rewards.ContainsKey("Волк")}");
            Console.WriteLine($"награда за Дракона есть: {rewards.ContainsKey("Дракон")}");
        }

        private static void DemoItemAlgorithms(Logger logger)
        {
            PrintSection(logger, "2. Алгоритмы над предметами: Inventory и Shop");

            Character hero = new Character("Герой", 100, 100);
            Weapon sword = new Weapon("Рунный меч", "Клинок с рунами", 15, new ItemEffect("Огонь", 5));
            Weapon axe = new Weapon("Топор", "Тяжёлый топор", 20, new ItemEffect("Лёд", 4));
            Potion potion = new Potion("Лечебное зелье", "Восстанавливает здоровье", PotionSizes.HealFor(PotionSize.Large), new ItemEffect("Лечение", 2));
            QuestItem key = new QuestItem("Золотой ключ", "Открывает ворота замка");

            hero.AddItem(sword);
            hero.AddItem(axe);
            hero.AddItem(potion);
            hero.AddItem(key);

            Console.WriteLine();
            Console.WriteLine("-- List.Sort: по названию");
            hero.SortInventoryByName();
            Console.Write(hero.GetInventoryInfo());

            Console.WriteLine();
            Console.WriteLine("-- Where + Select + Aggregate: стоимость непроданных предметов");
            Console.WriteLine(hero.GetInventoryValue());

            Console.WriteLine();
            Console.WriteLine("-- Where + ToList + MaxBy: самый дорогой непроданный предмет");
            BaseItem best = hero.FindMostExpensiveItem();
            Console.WriteLine(best is null ? "ничего" : best.Describe());

            Console.WriteLine();
            Console.WriteLine("-- Find: предмет по названию, затем продаём его");
            BaseItem found = hero.FindItem("Топор");
            if (found is ISellable sellable)
            {
                sellable.Sell("Торговец");
            }

            Console.WriteLine($"стоимость после продажи: {hero.GetInventoryValue()}");

            Console.WriteLine();
            Console.WriteLine("-- RemoveAll: убрать проданное");
            Console.WriteLine($"убрано: {hero.RemoveSoldItems()}");
            Console.WriteLine($"топор в инвентаре: {!(hero.FindItem("Топор") is null)}");

            Console.WriteLine();
            Console.WriteLine("-- Shop<Weapon>: Sort, MinBy, MaxBy, RemoveAll");
            Shop<Weapon> smithy = new Shop<Weapon>("Кузница");
            smithy.Add(new Weapon("Топор", "Тяжёлый топор", 20, new ItemEffect("Лёд", 4)));
            smithy.Add(new Weapon("Кинжал", "Короткий и острый", 8, new ItemEffect("Нет", 0)));
            smithy.Add(new Weapon("Лук", "Эльфийский лук", 10, new ItemEffect("Ветер", 3)));

            smithy.SortByPrice();

            Console.WriteLine($"самый дешёвый: {smithy.FindCheapest().Name}");
            Console.WriteLine($"самый дорогой: {smithy.FindMostExpensive().Name}");

            smithy.SellAt(0, "Герой");
            int removed = smithy.RemoveSold();
            Console.WriteLine($"убрано проданных: {removed}, осталось: {smithy.Count}");
        }

        private static void DemoEnemyAlgorithms(Logger logger)
        {
            PrintSection(logger, "3. Алгоритмы над противниками: Any, Where, Find, Select, Sort");

            List<Enemy> wave = new List<Enemy>
            {
                new Enemy("Гоблин", 30, number => 5),
                new Enemy("Волк", 45, number => 8),
                new Enemy("Бандит", 20, number => 4 + number),
                new Enemy("Тролль", 80, number => 4 * number)
            };

            wave[2].TakeDamage(25);

            Func<Enemy, bool> isAlive = enemy => enemy.IsAlive;

            Console.WriteLine($"кто-то побеждён: {wave.Any(enemy => !enemy.IsAlive)}");

            List<Enemy> alive = wave.Where(isAlive).ToList();
            Console.WriteLine($"живых: {alive.Count} из {wave.Count}");

            Enemy weakest = alive.MinBy(enemy => enemy.Health);
            Enemy strongest = alive.MaxBy(enemy => enemy.Health);
            Console.WriteLine($"слабейший: {weakest.Name}, сильнейший: {strongest.Name}");

            const int round = 3;
            Enemy dangerous = alive.Find(enemy => enemy.Attack(round) >= 10);
            if (dangerous != null)
            {
                Console.WriteLine($"первый, кто бьёт на 10+ в раунде {round}: {dangerous.Name}");
            }

            alive.Sort((left, right) => right.Health.CompareTo(left.Health));

            List<string> names = alive.Select(enemy => enemy.Name).ToList();
            LinkedList<string> turnOrder = new LinkedList<string>(names.Prepend("Герой"));
            Console.Write("очередь ходов: ");
            PrintAll(turnOrder);

            turnOrder.Remove("Волк");
            Console.Write("после бегства Волка: ");
            PrintAll(turnOrder);

            var attacks = alive.Select(enemy => enemy.Attack(round));
            Console.Write($"атаки в раунде {round} (Select): ");
            PrintAll(attacks);

            var aliveNames = wave.Where(isAlive).Select(enemy => enemy.Name);
            Console.Write("имена живых (Where + Select): ");
            PrintAll(aliveNames);

            int defeated = wave.RemoveAll(enemy => !enemy.IsAlive);
            Console.WriteLine($"убрано побеждённых: {defeated}, осталось: {wave.Count}");
        }

        private static void DemoVariant(Logger logger)
        {
            PrintSection(logger, "4. Вместо std::variant: abstract record и switch");

            Character hero = new Character("Герой", 100, 100);

            List<Reward> rewards = new List<Reward>
            {
                new GoldReward(new Gold(25)),
                new ExperienceReward(40),
                new ItemReward(new Potion("Кровь тролля", "Густая и тёплая",
                    PotionSizes.HealFor(PotionSize.Large), new ItemEffect("Регенерация", 3))),
                new GoldReward(new Gold(10))
            };

            foreach (Reward reward in rewards)
            {
                Console.WriteLine($"награда: {Rewards.Describe(reward)}");
                Rewards.Apply(hero, reward);
            }

            Console.WriteLine(hero);

            int goldRewards = rewards.Count(reward => reward is GoldReward);
            Console.WriteLine($"наград золотом: {goldRewards}");
        }

        private static void DemoCapture(Logger logger)
        {
            PrintSection(logger, "5. Захват переменных: сама переменная, копия, this");

            List<Weapon> arsenal = new List<Weapon>
            {
                new Weapon("Кинжал", "Короткий и острый", 10, new ItemEffect("Нет", 0)),
                new Weapon("Лук", "Эльфийский лук", 15, new ItemEffect("Ветер", 3)),
                new Weapon("Топор", "Тяжёлый топор", 20, new ItemEffect("Лёд", 4)),
                new Weapon("Молот", "Медленный и тяжёлый", 25, new ItemEffect("Землетрясение", 6))
            };

            int minDamage = 10;

            Func<Weapon, bool> byVariable = weapon => weapon.Damage > minDamage;

            int snapshot = minDamage;
            Func<Weapon, bool> byCopy = weapon => weapon.Damage > snapshot;

            minDamage = 18;

            Console.WriteLine($"minDamage изменили на {minDamage}");
            Console.WriteLine($"сама переменная (сравнивает с 18): {arsenal.Count(byVariable)}");
            Console.WriteLine($"копия (сравнивает с 10):           {arsenal.Count(byCopy)}");

            Console.WriteLine();
            Console.WriteLine("-- this: зелье, которое не пропадёт зря");
            Character hero = new Character("Герой", 100, 100);
            hero.AddItem(new Potion("Большое зелье", "Горькое", PotionSizes.HealFor(PotionSize.Large), new ItemEffect("Лечение", 3)));
            hero.AddItem(new Potion("Среднее зелье", "Сладкое", PotionSizes.HealFor(PotionSize.Medium), new ItemEffect("Лечение", 2)));

            hero.TakeDamage(40);
            BaseItem useful = hero.FindUsefulPotion();
            Console.WriteLine($"не хватает 40 здоровья, подходит: {(useful is null ? "нет" : useful.Name)}");

            hero.TakeDamage(35);
            BaseItem usefulNow = hero.FindUsefulPotion();
            Console.WriteLine($"не хватает 75 здоровья, подходит: {(usefulNow is null ? "нет" : usefulNow.Name)}");
        }

        private static void DemoFunctionField(Logger logger)
        {
            PrintSection(logger, "6. Func в свойстве: правило атаки противника");

            Character hero = new Character("Герой", 200, 200);
            hero.Policy = new LightArmor();

            Enemy goblin = new Enemy("Гоблин", 30, number => 10);

            Console.WriteLine("-- ровная атака:");
            for (int round = 1; round <= 3; round++)
            {
                hero.TakeDamage(goblin.Attack(round));
            }

            const int rage = 3;
            goblin.AttackRule = number => rage * number;

            Console.WriteLine("-- атака в ярости:");
            for (int round = 1; round <= 3; round++)
            {
                hero.TakeDamage(goblin.Attack(round));
            }
        }

        private static void DemoGenericMethod(Logger logger)
        {
            PrintSection(logger, "7. Обобщённых лямбд нет: обобщённый метод PrintAll<T>");

            List<Gold> prices = new List<Gold> { new Gold(100), new Gold(200), new Gold(80) };
            LinkedList<string> names = new LinkedList<string>(new[] { "Топор", "Лук", "Кинжал" });
            int[] heals = { 10, 25, 50 };

            Console.Write("List<Gold>:     ");
            PrintAll(prices);
            Console.Write("LinkedList:     ");
            PrintAll(names);
            Console.Write("int[]:          ");
            PrintAll(heals);

            List<Reward> rewards = new List<Reward>
            {
                new GoldReward(new Gold(25)),
                new ExperienceReward(40),
                new GoldReward(new Gold(10))
            };

            Gold total = rewards.OfType<GoldReward>().Aggregate(Gold.Zero, (sum, reward) => sum + reward.Amount);

            Console.WriteLine($"золота в наградах: {total}");
        }
    }
}
