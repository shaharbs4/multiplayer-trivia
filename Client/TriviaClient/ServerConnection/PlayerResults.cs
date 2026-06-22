using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using Newtonsoft.Json;

namespace TriviaClient.ServerConnection
{
    public class PlayerResults
    {
        [JsonProperty("username")]
        public string Username { get; set; } = "";
        [JsonProperty("correctAnswerCount")]
        public uint CorrectAnswersCount { get; set; }
        [JsonProperty("wrongAnswerCount")]
        public uint WrongAnswersCount { get; set; }
        [JsonProperty("averageAnswerTime")]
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
                double timeScore = 1.5 / AverageAnswerTime * 300;
                return (int)(accuracy * (800 + timeScore));
            }
        }
        public int Rank { get; set; }
    }
}
