using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace TriviaClient.ServerConnection
{
    internal class CreateRoomResponse
    {
        public uint Status {  get; set; }
        public uint RoomId { get; set; }
    }
}
