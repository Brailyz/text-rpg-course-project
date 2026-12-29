using System;
using System.Collections.Generic;
using System.Linq;

namespace TextRpg
{
    public sealed class Quest : IDescribable
    {
        private readonly string _title;
        private readonly List<Enemy> _targets;
        private readonly List<Reward> _rewards;
        private readonly Action? _onComplete;

        public QuestState State { get; private set; } = QuestState.Available;
        public bool CanComplete => State == QuestState.Active && _targets.All(e => !e.IsAlive);

        public Quest(string title, List<Enemy> targets, List<Reward> rewards, Action? onComplete = null)
        {
            _title = title;
            _targets = targets;
            _rewards = rewards;
            _onComplete = onComplete;
        }

        public void Accept()
        {
            if (State != QuestState.Available)
            {
                throw new GameException("Это задание нельзя принять.");
            }
            State = QuestState.Active;
        }

        public void Complete(Hero hero)
        {
            if (!CanComplete)
            {
                throw new GameException("Условия задания не выполнены.");
            }
            State = QuestState.Completed;
            _rewards.ForEach(reward => reward.Apply(hero));
            _onComplete?.Invoke();
        }

        public void Fail()
        {
            if (State == QuestState.Active)
            {
                State = QuestState.Failed;
            }
        }

        public string Describe()
        {
            string state = State switch
            {
                QuestState.Available => "доступно",
                QuestState.Active => "активно",
                QuestState.Completed => "выполнено",
                _ => "провалено",
            };
            return $"{_title} — {state}";
        }

        public override string ToString() => Describe();
    }
}
