using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace TriviaClient.ViewModels
{
    internal class RoomDisplayModel
    {
        public RoomDisplayModel(int roomId, string roomName, int maxPlayers,
            int numberOfQuestions, int timePerQuestion, bool isActive)
        {
            RoomId = roomId;
            RoomName = roomName;
            MaxPlayers = maxPlayers;
            NumberOfQuestions = numberOfQuestions;
            TimePerQuestion = timePerQuestion;
            IsActive = isActive;
        }

        public int RoomId { get; }
        public string RoomName { get; }
        public int MaxPlayers { get; }
        public int NumberOfQuestions { get; }
        public int TimePerQuestion { get; }
        public bool IsActive { get; }
    }
}
