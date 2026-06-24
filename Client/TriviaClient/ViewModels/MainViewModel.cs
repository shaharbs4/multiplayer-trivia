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
            CurrentView = new LoginViewModel(this);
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

        public void ShowGame(uint timePerQuestion, uint numOfQuestion)
        {
            CurrentView = new GameViewModel(this, timePerQuestion, numOfQuestion);
        }

        public void ShowGameResult(List<PlayerResults> playerResults)
        {
            CurrentView = new GameResultViewModel(this, playerResults);
        }

        public void ShowAddQuestion()
        {
            CurrentView = new AddQuestionViewModel(this);
        }
    }
}
