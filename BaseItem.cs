namespace TextRpg
{
    public abstract class BaseItem : IDescribable
    {
        public string Name { get; }
        public int RequiredExperience { get; }
        public virtual bool IsConsumed => false;

        protected BaseItem(string name, int requiredExperience = 0)
        {
            Name = name;
            RequiredExperience = requiredExperience;
        }

        public bool CanBeUsedBy(int experience) => experience >= RequiredExperience;
        public abstract void Use(Hero hero);
        public abstract string Describe();
        public override string ToString() => Describe();
    }
}
