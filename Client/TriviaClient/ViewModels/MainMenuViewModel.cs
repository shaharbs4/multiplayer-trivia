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
        }

        public ICommand JoinRoomCommand { get; }
        public ICommand CreateRoomCommand { get; }
        public ICommand MyStatusCommand { get; }
        public ICommand BestScoresCommand { get; }
        public ICommand LogoutCommand { get; }

        //functions will be replaced with new screens
        private void JoinRoom()
        {
            System.Windows.MessageBox.Show("join room screen");
        }
        private void CreateRoom()
        {
            System.Windows.MessageBox.Show("create room screen");
        }
        private void MyStatus()
        {
            System.Windows.MessageBox.Show("my status screen");
        }
        private void BestScores()
        {
            System.Windows.MessageBox.Show("best scores screen");
        }

        private void Logout()
        {
            StatusResponse logoutResponse = _main.Communicator.SendRequest<EmptyRequest, StatusResponse>(CODES.LOGOUT_REQUEST, new EmptyRequest());
            if (logoutResponse.status == Constants.SUCCESS)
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
