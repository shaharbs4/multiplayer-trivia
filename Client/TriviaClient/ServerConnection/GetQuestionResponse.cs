using System;
using System.Collections.Generic;
using System.Data;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace TriviaClient.ServerConnection
{
    internal class GetQuestionResponse
    {
        public uint Status { get; set; }
        public string Question { get; set; } = "";
        public Dictionary<uint, string> Answers { get; set; } = new Dictionary<uint, string>();
    }
}
