using System;

namespace TextRpg
{
    public sealed class RequirementException : GameException
    {
        public RequirementException(string item, int experience)
            : base($"«{item}»: требуется опыт {experience}.") { }
    }
}
