using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using TriviaClient.Utils;
using System.Windows.Input;
using TriviaClient.ServerConnection;

namespace TriviaClient.ViewModels
{
    internal class CreateRoomViewModel : ViewModelBase
    {
        MainViewModel _main;
        public ICommand BackCommand { get; }
        public ICommand CreateCommand { get; }

        public CreateRoomViewModel(MainViewModel main)
        {
            _main = main;
            BackCommand = new Command(() => _main.ShowMainMenu());
            CreateCommand = new Command(CreateRoom);
        }

        private string _roomName = "Room_Name";
        private uint _maxPlayers=2;
        private uint _numberOfQuestions=10;
        private uint _timePerQuestion=5;

        public string RoomName
        {
            get => _roomName;
            set => UpdateProperty(ref _roomName, value);
        }

        public uint MaxPlayers
        {
            get => _maxPlayers;
            set => UpdateProperty(ref _maxPlayers, value);
        }

        public uint NumberOfQuestions
        {
            get => _numberOfQuestions;
            set => UpdateProperty(ref _numberOfQuestions, value);
        }

        public uint TimePerQuestion
        {
            get => _timePerQuestion;
            set => UpdateProperty(ref _timePerQuestion, value);
        }



        private void CreateRoom()
        {
            CreateRoomRequest createRoomRequest = new CreateRoomRequest();
            createRoomRequest.RoomName = RoomName;
            createRoomRequest.MaxUsers = MaxPlayers;
            createRoomRequest.QuestionCount = NumberOfQuestions;
            createRoomRequest.AnswerTimeout = TimePerQuestion;

            CreateRoomResponse createRoomResponse = _main.Communicator.SendRequest<CreateRoomRequest, CreateRoomResponse>(CODES.CREATE_ROOM_REQUEST, createRoomRequest);
            if (createRoomResponse.Status == Constants.SUCCESS)
            {
                _main.ShowRoomLobby(createRoomResponse.RoomId, true); // whoever creates the room automatically joins the lobby
            }
            else
            {
                System.Windows.MessageBox.Show("unable to create room!");
            }
        }
    }
}
