using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace TriviaClient.ServerConnection
{
    internal class CreateRoomRequest
    {
        public string RoomName { get; set; } = "";
        public uint MaxUsers { get; set; } = 0;
        public uint QuestionCount { get; set; } = 0;
        public uint AnswerTimeout { get; set; } = 0;
    }
}
