using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Input;
using TriviaClient.ServerConnection;
using TriviaClient.Utils;

namespace TriviaClient.ViewModels
{
    internal class MainMenuViewModel: ViewModelBase
    {
        private MainViewModel _main;

        public MainMenuViewModel(MainViewModel main)
        {
            _main = main;
            JoinRoomCommand = new Command(() => _main.ShowJoinRoom());
            CreateRoomCommand = new Command(() => _main.ShowCreateRoom());
            MyStatusCommand = new Command(() => _main.ShowPersonalStatistics());
            BestScoresCommand = new Command(() => _main.ShowHighScores());
            LogoutCommand = new Command(Logout);
            AddQuestionCommand = new Command(() => _main.ShowAddQuestion());
        }

        public ICommand JoinRoomCommand { get; }
        public ICommand CreateRoomCommand { get; }
        public ICommand MyStatusCommand { get; }
        public ICommand BestScoresCommand { get; }
        public ICommand LogoutCommand { get; }
        public ICommand AddQuestionCommand { get; }

        private void Logout()
        {
            StatusResponse logoutResponse = _main.Communicator.SendRequest<EmptyRequest, StatusResponse>(CODES.LOGOUT_REQUEST, new EmptyRequest());
            if (logoutResponse.Status == Constants.SUCCESS)
            {
                _main.ShowLogin();
            }
            else
            {
                System.Windows.MessageBox.Show("Could not logout!");
            }
        }

    }
}
