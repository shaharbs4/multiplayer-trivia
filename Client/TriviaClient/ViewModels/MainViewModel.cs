using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using TriviaClient.ServerConnection;

namespace TriviaClient.ViewModels
{
    public class MainViewModel : ViewModelBase
    {
        private object? _currentView;
        internal Communicator Communicator { get; private set; }

        public object? CurrentView
        {
            get => _currentView;
            set => UpdateProperty(ref _currentView, value);
        }

        public MainViewModel()
        {
            List<PlayerResults> Results = new List<PlayerResults>();
            Results.Add(new PlayerResults
            {
                Username = "Shahar",
                CorrectAnswersCount = 6,
                WrongAnswersCount = 6,
                AverageAnswerTime = 3
            });

            Results.Add(new PlayerResults
            {
                Username = "Daniel",
                CorrectAnswersCount = 8,
                WrongAnswersCount = 8,
                AverageAnswerTime = 2
            });
            Results.Add(new PlayerResults
            {
                Username = "aaaa",
                CorrectAnswersCount = 20,
                WrongAnswersCount = 7,
                AverageAnswerTime = 5
            });
            CurrentView = new GameResultViewModel(this, Results);
            //CurrentView = new LoginViewModel(this);
            Communicator = new Communicator("127.0.0.1", Constants.PORT);
        }
        public void OnWindowClosing()
        {
            if (CurrentView is RoomLobbyViewModel roomLobbyViewModel)
            {
                roomLobbyViewModel.LeaveRoom();
            }
        }

        public void ShowSignup()
        {
            CurrentView = new SignupViewModel(this);
        }

        public void ShowLogin()
        {
            CurrentView = new LoginViewModel(this);
        }

        public void ShowMainMenu()
        {
            CurrentView = new MainMenuViewModel(this);
        }

        public void ShowCreateRoom()
        {
            CurrentView = new CreateRoomViewModel(this);
        }

        public void ShowJoinRoom()
        {
            CurrentView = new JoinRoomViewModel(this);
        }

        public void ShowRoomLobby(uint selectedRoomID, bool isAdmin)
        {
            CurrentView = new RoomLobbyViewModel(this, selectedRoomID, isAdmin);
        }

        public void ShowPersonalStatistics()
        {
            CurrentView = new PersonalStatisticsViewModel(this);
        }

        public void ShowHighScores()
        {
            CurrentView = new HighScoresViewModel(this);
        }

    }
}
