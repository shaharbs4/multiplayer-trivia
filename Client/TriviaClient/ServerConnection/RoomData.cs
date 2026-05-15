using Newtonsoft.Json;

namespace TriviaClient.ServerConnection
{
    internal class RoomData
    {
        public uint Id { get; set; }

        public string Name { get; set; } = "";

        public uint MaxPlayers { get; set; }

        public uint NumOfQuestionsInGame { get; set; }

        public uint TimePerQuestion { get; set; }

        public uint Status { get; set; }
    }
}