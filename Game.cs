using System;
using System.Collections.Generic;
using System.Linq;

namespace TextRpg
{
    public sealed class Game
    {
        private Hero _hero = null!;
        private Location _current = null!;
        private Quest _mainQuest = null!;

        private static string ReadLine()
        {
            string? line = Console.ReadLine();
            if (line is null)
            {
                Environment.Exit(0);
            }
            return line;
        }

        private static int ReadNumber(int max)
        {
            while (true)
            {
                Console.Write("> ");
                if (int.TryParse(ReadLine(), out int number) && number >= 0 && number <= max)
                {
                    return number;
                }
                Console.WriteLine($"Введите число от 0 до {max}.");
            }
        }

        private static T? Choose<T>(IReadOnlyList<T> options) where T : class, IDescribable
        {
            if (options.Count == 0)
            {
                Console.WriteLine("Здесь ничего нет.");
                return null;
            }
            for (int i = 0; i < options.Count; i++)
            {
                Console.WriteLine($"{i + 1}. {options[i].Describe()}");
            }
            Console.WriteLine("0. Назад");
            int choice = ReadNumber(options.Count);
            return choice == 0 ? null : options[choice - 1];
        }

        private void CreateWorld()
        {
            var village = new Location("Деревня");
            var forest = new Location("Тёмный лес");
            var cave = new Location("Пещера");
            var mountain = new Location("Драконья гора", false);
            Location.Connect(village, forest);
            Location.Connect(forest, cave);
            Location.Connect(forest, mountain);
            _current = village;

            village.Items.Add(new Weapon("Ржавый меч", 7));
            village.Items.Add(new Potion("Малое зелье", 40));
            forest.Items.Add(new Armor("Кольчуга", 5));
            cave.Items.Add(new Weapon("Драконобой", 18, 50));
            cave.Items.Add(new Potion("Большое зелье", 70));

            var orc = new Orc("Орк-разбойник", new Potion("Трофейное зелье", 30));
            var dragon = new Dragon("Дракон Игнар");
            forest.AddEnemy(orc);
            cave.AddEnemy(new Orc("Орк-страж", new Armor("Латы стража", 8, 50)));
            cave.AddEnemy(new Orc("Орк-дозорный"));
            mountain.AddEnemy(dragon);

            var elder = new NPC("Староста", "Деревне нужна помощь.");
            elder.AddQuest(new Quest("Победить орка в лесу (откроет путь на гору)",
                new() { orc },
                new() { new Reward(30, new Potion("Зелье старосты", 50)) },
                () =>
                {
                    mountain.Open();
                    Console.WriteLine("Открыт путь: Драконья гора!");
                }));
            _mainQuest = new Quest("Главное задание: победить дракона",
                new() { dragon }, new() { new Reward(100) });
            elder.AddQuest(_mainQuest);
            village.NPCs.Add(elder);
            village.NPCs.Add(new NPC("Охотник",
                "Дракон каждый третий ход дышит пламенем — в этот момент защищайся. Меч для него лежит в пещере."));
        }

        private void Travel()
        {
            Location? target = Choose(_current.Neighbors);
            if (target is null)
            {
                return;
            }
            if (!target.CanEnterFrom(_current))
            {
                throw new GameException("Путь туда ещё закрыт.");
            }
            _current = target;
        }

        private void TalkToNPC()
        {
            NPC? npc = Choose(_current.NPCs);
            if (npc is null)
            {
                return;
            }
            Console.WriteLine(npc.Talk(_hero));

            foreach (Quest quest in _hero.Quests.Where(npc.CheckQuest))
            {
                quest.Complete(_hero);
                Console.WriteLine($"Задание: {quest}");
            }
            if (_mainQuest.State == QuestState.Completed)
            {
                return;
            }
            List<Quest> quests = npc.OfferQuests();
            if (quests.Count == 0)
            {
                return;
            }
            Console.WriteLine("Доступные задания:");
            if (Choose(quests) is { } offered)
            {
                _hero.AcceptQuest(offered);
                Console.WriteLine("Задание принято.");
            }
        }

        private void PickUpItem()
        {
            if (Choose(_current.Items) is { } item)
            {
                _current.Items.Remove(item);
                _hero.ReceiveItem(item);
            }
        }

        private void UseInventory()
        {
            if (Choose(_hero.Inventory.Items) is { } item)
            {
                _hero.Use(item);
                Console.WriteLine(_hero);
            }
        }

        private void Fight()
        {
            List<Enemy> enemies = _current.GetAliveEnemies();
            if (enemies.Count == 0)
            {
                Console.WriteLine("Врагов здесь нет.");
                return;
            }
            var battle = new Battle(_hero, enemies);
            battle.Start();

            while (!battle.IsFinished)
            {
                Console.WriteLine($"\n{_hero}");
                _current.GetAliveEnemies().ForEach(e => Console.WriteLine($"Враг: {e}"));
                Console.WriteLine("1. Атаковать  2. Защищаться  3. Использовать предмет  4. Мощный удар");
                try
                {
                    switch (ReadNumber(4))
                    {
                        case 1:
                            Enemy? target = Choose(_current.GetAliveEnemies());
                            if (target is null) { continue; }
                            battle.HeroAttack(target);
                            break;
                        case 2:
                            battle.HeroDefend();
                            break;
                        case 3:
                            BaseItem? item = Choose(_hero.Inventory.Items);
                            if (item is null) { continue; }
                            battle.HeroUseItem(item);
                            break;
                        case 4:
                            Enemy? strikeTarget = Choose(_current.GetAliveEnemies());
                            if (strikeTarget is null) { continue; }
                            battle.HeroPowerStrike(strikeTarget);
                            break;
                        default:
                            continue;
                    }
                }
                catch (GameException error)
                {
                    Console.WriteLine(error.Message);
                    continue;
                }
                battle.EnemyTurn();
            }

            if (battle.IsVictory)
            {
                Console.WriteLine("Победа!");
                battle.GiveRewards();
            }
            else
            {
                _hero.FailActiveQuests();
            }
        }

        private void ShowStatus()
        {
            Console.WriteLine($"{_hero}\nИнвентарь:");
            foreach (BaseItem item in _hero.Inventory.Items)
            {
                Console.WriteLine($"  {item}");
            }
            Console.WriteLine("Задания:");
            foreach (Quest quest in _hero.Quests)
            {
                Console.WriteLine($"  {quest}");
            }
        }

        public void Run()
        {
            Console.Write("=== Тень дракона ===\nВведите имя героя: ");
            string name = ReadLine().Replace("\0", "").Trim();
            _hero = new Hero(name.Length == 0 ? "Странник" : name);
            CreateWorld();

            while (_hero.IsAlive && _mainQuest.State != QuestState.Completed)
            {
                Console.WriteLine($"\n--- {_current} ---");
                _current.GetAliveEnemies().ForEach(e => Console.WriteLine($"Здесь враг: {e}"));
                Console.WriteLine("1. Идти  2. Поговорить  3. Подобрать предмет  4. Инвентарь\n" +
                                  "5. Сражаться  6. О герое  0. Выход");
                try
                {
                    switch (ReadNumber(6))
                    {
                        case 1: Travel(); break;
                        case 2: TalkToNPC(); break;
                        case 3: PickUpItem(); break;
                        case 4: UseInventory(); break;
                        case 5: Fight(); break;
                        case 6: ShowStatus(); break;
                        default: return;
                    }
                }
                catch (GameException error)
                {
                    Console.WriteLine(error.Message);
                }
            }

            Console.WriteLine(_hero.IsAlive ? "\nДракон повержен. Победа!" : "\nГерой погиб. Игра окончена.");
        }
    }
}
