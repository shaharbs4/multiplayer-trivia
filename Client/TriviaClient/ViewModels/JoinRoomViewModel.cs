using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Input;
using TriviaClient.Utils;

namespace TriviaClient.ViewModels
{
    internal class JoinRoomViewModel : ViewModelBase
    {
        public ICommand BackCommand { get; }
        public ICommand RefreshCommand { get; }
        public ICommand JoinSelectedRoomCommand { get; }
        private MainViewModel _main;

        public JoinRoomViewModel(MainViewModel main)
        {
            _main = main;
            BackCommand = new Command(() => _main.ShowMainMenu());
            RefreshCommand = new Command(Refresh);
            JoinSelectedRoomCommand = new Command(JoinRoom);
        }

        public void Refresh()
        {
            _main.ShowMainMenu();
        }

        public void JoinRoom()
        {
            _main.ShowRoomLobby();
        }
    }
}
