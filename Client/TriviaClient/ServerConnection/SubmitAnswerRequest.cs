using Newtonsoft.Json;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace TriviaClient.ServerConnection
{
    internal class SubmitAnswerRequest
    {
        [JsonProperty("answerId")]
        public uint AnswerId { get; set; }
    }
}
