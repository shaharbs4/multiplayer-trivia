using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using TriviaClient.Utils;
using System.Windows.Input;

namespace TriviaClient.ViewModels
{
    internal class CreateRoomViewModel: ViewModelBase
    {
        MainViewModel _main;

        public CreateRoomViewModel(MainViewModel main)
        {
            _main = main;
            BackCommand = new Command(() => _main.ShowMainMenu());
            CreateCommand = new Command(CreateRoom);
        }

        private string _roomName = "";
        private int _maxPlayers;
        private int _numberOfQuestions;
        private int _timePerQuestion;

        public string RoomName
        {
            get => _roomName;
            set => UpdateProperty(ref _roomName, value);
        }

        public int MaxPlayers
        {
            get => _maxPlayers;
            set => UpdateProperty(ref _maxPlayers, value);
        }

        public int NumberOfQuestions
        {
            get => _numberOfQuestions;
            set => UpdateProperty(ref _numberOfQuestions, value);
        }

        public int TimePerQuestion
        {
            get => _timePerQuestion;
            set => UpdateProperty(ref _timePerQuestion, value);
        }

        public ICommand BackCommand { get; }
        public ICommand CreateCommand { get; }

        private void CreateRoom()
        {
            System.Windows.MessageBox.Show("create room");// will be replaced with new screen
        }
    }
}
