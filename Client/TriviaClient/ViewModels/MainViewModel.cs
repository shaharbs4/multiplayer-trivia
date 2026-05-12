using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace TriviaClient.ViewModels
{
    public class MainViewModel : ViewModelBase
    {
        private object? _currentView;

        public object? CurrentView
        {
            get => _currentView;
            set => UpdateProperty(ref _currentView, value);
        }

        public MainViewModel()
        {
            CurrentView = new LoginViewModel(this);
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

        public void ShowRoomLobby()
        {
            CurrentView = new RoomLobbyViewModel(this);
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
