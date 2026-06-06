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

        public int Score
        {
            get
            {
                // Prevent division by zero
                uint totalAnswers = CorrectAnswersCount + WrongAnswersCount;
                if (totalAnswers == 0 || AverageAnswerTime == 0)
                    return 0;

                double accuracy = (double)CorrectAnswersCount / totalAnswers;
                double timeScore = 1.5 / AverageAnswerTime * 200;
                return (int)(accuracy * 800 + timeScore);
            }
        }
        public int Rank { get; set; }
    }
}
