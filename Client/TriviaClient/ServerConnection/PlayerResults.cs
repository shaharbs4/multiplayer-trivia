using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace TriviaClient.ServerConnection
{
    internal class PlayerResults
    {
        public string Username { get; set; } = "";
        public uint CorrectAnswersCount { get; set; }
        public uint WrongAnswersCount { get; set; }
        public uint AverageAnswerTime { get; set; }
    }
}
