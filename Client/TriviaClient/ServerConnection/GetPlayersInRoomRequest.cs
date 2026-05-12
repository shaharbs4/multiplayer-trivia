using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace TriviaClient.ServerConnection
{
    internal class GetPlayersInRoomRequest
    {
        public uint RoomId { get; set; } = 0;
    }
}
