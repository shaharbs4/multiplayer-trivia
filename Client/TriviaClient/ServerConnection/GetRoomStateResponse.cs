using System;
using System.Collections.Generic;
using System.Linq;
using System.Numerics;
using System.Text;
using System.Threading.Tasks;

namespace TriviaClient.ServerConnection
{
    internal class GetRoomStateResponse
    {
        public uint Status {  get; set; }
        public bool HasGameBegun { get; set; }
        public Vector<string> Players { get; set; } = new Vector<string>();
        public uint QuestionCount { get; set; }
        public uint AnswerTimeout { get; set; }
    }
}
