using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using Newtonsoft.Json;
using System.Collections.Generic;

namespace TriviaClient.ServerConnection
{
    internal class GetPersonalStatsResponse
    {
        public uint status { get; set; }
        public List<string> statistics { get; set; } = new();
    }
}
