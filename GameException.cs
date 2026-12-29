using System;

namespace TextRpg
{

    public class GameException : Exception
    {
        public GameException(string message) : base(message) { }
    }
}
