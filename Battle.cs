using System;
using System.Collections.Generic;
using System.Linq;

namespace TextRpg
{
    public sealed class Battle
    {
        private readonly Hero _hero;
        private readonly List<Enemy> _enemies;
        private int _round;
        private bool _isPowerUsed;

        public bool IsVictory => _hero.IsAlive && _enemies.All(e => !e.IsAlive);
        public bool IsFinished => !_hero.IsAlive || IsVictory;

        public Battle(Hero hero, List<Enemy> enemies)
        {
            _hero = hero;
            _enemies = enemies;
        }

        public void Start()
        {
            if (_enemies.Count == 0 || !_hero.IsAlive)
            {
                throw new GameException("Бой невозможен.");
            }
            _round = 1;
            Console.WriteLine("\n*** Начинается бой! ***");
        }

        public void HeroAttack(Enemy target) => _hero.Attack(target);
        public void HeroUseItem(BaseItem item) => _hero.Use(item);

        public void HeroPowerStrike(Enemy target)
        {
            if (_isPowerUsed)
            {
                throw new GameException("Мощный удар можно применить только раз за бой.");
            }
            _hero.Attack(target, 2);
            _isPowerUsed = true;
        }

        public void HeroDefend()
        {
            _hero.IsDefending = true;
            Console.WriteLine($"{_hero.Name} защищается: урон в этом раунде вдвое меньше.");
        }

        public void EnemyTurn()
        {
            foreach (Enemy enemy in _enemies.Where(e => e.IsAlive))
            {
                if (_hero.IsAlive)
                {
                    enemy.Attack(_hero);
                }
            }
            _hero.IsDefending = false;
            _round++;
        }

        public void GiveRewards()
        {
            if (!IsVictory)
            {
                throw new GameException("Награда выдаётся только за победу.");
            }
            _enemies.ForEach(enemy => enemy.GiveReward(_hero));
            _enemies.Clear();
        }
    }
}
