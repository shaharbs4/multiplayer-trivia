using System;
using System.Collections.Generic;
using System.Data;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using Newtonsoft.Json;
using Newtonsoft.Json.Linq;

namespace TriviaClient.ServerConnection
{
    internal class GetQuestionResponse
    {
        [JsonProperty("status")]
        public uint Status { get; set; }
        [JsonProperty("question")]
        public string Question { get; set; } = "";
        [JsonProperty("answers")] 
        public List<JArray> Answers { get; set; } = new List<JArray>();
    }
}
