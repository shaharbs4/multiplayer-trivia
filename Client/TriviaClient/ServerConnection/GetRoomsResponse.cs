using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using Newtonsoft.Json;
using System.Collections.Generic;

namespace TriviaClient.ServerConnection
{
    internal class GetRoomsResponse
    {
        public uint status { get; set; }
        public List<RoomData> rooms { get; set; } = new();
    }
}
