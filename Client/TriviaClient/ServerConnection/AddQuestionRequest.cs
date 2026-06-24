using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using Newtonsoft.Json;

namespace TriviaClient.ServerConnection
{
    internal class AddQuestionRequest
    {
        [JsonProperty("question")]
        public string Question { get; set; } = "";

        [JsonProperty("answers")]
        public List<string> Answers { get; set; } = new List<string>();

        [JsonProperty("correctAnswerId")]
        public int CorrectAnswerId { get; set; }
    }
}
