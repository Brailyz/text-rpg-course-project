using System.Collections.Generic;
using System.Linq;

namespace TextRpg
{
    public sealed class NPC : Character
    {
        private readonly string _info;
        private readonly List<Quest> _quests = new();

        public NPC(string name, string info) : base(name, 50) => _info = info;

        public bool CheckQuest(Quest quest) => _quests.Contains(quest) && quest.CanComplete;

        public void AddQuest(Quest quest) => _quests.Add(quest);
        public string Talk(Hero hero) => $"{Name}: «Здравствуй, {hero.Name}! {_info}»";
        public List<Quest> OfferQuests() => _quests.Where(q => q.State == QuestState.Available).ToList();
        public override string Describe() => Name;
    }
}
