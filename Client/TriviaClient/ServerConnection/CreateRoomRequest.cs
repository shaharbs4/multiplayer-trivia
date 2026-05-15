using Newtonsoft.Json;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace TriviaClient.ServerConnection
{
    internal class CreateRoomRequest
    {
        [JsonProperty("roomName")]//matches the JSON property name expected by the server
        public string RoomName { get; set; } = "";
        
        [JsonProperty("maxUsers")]
        public uint MaxUsers { get; set; } = 0;

        [JsonProperty("questionCount")]
        public uint QuestionCount { get; set; } = 0;
        
        [JsonProperty("answerTimeout")]
        public uint AnswerTimeout { get; set; } = 0;
    }
}
