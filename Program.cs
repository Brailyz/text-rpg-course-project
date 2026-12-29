using System;
using System.Text;

namespace TextRpg
{
    public static class Program
    {
        public static void Main()
        {
            Console.OutputEncoding = Encoding.UTF8;
            Console.InputEncoding = Encoding.UTF8;
            new Game().Run();
        }
    }
}
