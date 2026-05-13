using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace TriviaClient.ServerConnection
{
    internal class CreateRoomResponse
    {
        public uint status {  get; set; }
        public uint roomId { get; set; }
    }
}
