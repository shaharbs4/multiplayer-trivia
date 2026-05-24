using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace TriviaClient.ServerConnection
{
    internal class GetGameResultsResponse
    {
        public uint Status { get; set; }
        public List<PlayerResults> Results { get; set; } = new List<PlayerResults>();
    }
}
