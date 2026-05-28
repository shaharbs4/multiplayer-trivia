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
        public uint Status { get; set; }
        public List<RoomData> Rooms { get; set; } = new List<RoomData>();
    }
}
