using Newtonsoft.Json;

namespace TriviaClient.ServerConnection
{
    internal class RoomData
    {
        public uint id { get; set; }

        public string name { get; set; } = "";

        public uint maxPlayers { get; set; }

        public uint numOfQuestionsInGame { get; set; }

        public uint timePerQuestion { get; set; }

        public uint status { get; set; }
    }
}