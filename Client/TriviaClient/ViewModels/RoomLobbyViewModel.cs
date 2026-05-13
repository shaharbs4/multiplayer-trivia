using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Input;
using TriviaClient.ServerConnection;
using TriviaClient.Utils;

namespace TriviaClient.ViewModels
{
    internal class RoomLobbyViewModel : ViewModelBase
    {
        private MainViewModel _main;
        public ICommand BackCommand { get; }
        public string admin { get; }
        public ObservableCollection<string> ConnectedPlayers { get; }

        
        public RoomLobbyViewModel(MainViewModel main, uint selectedRoomID) 
        {
            _main = main;
            BackCommand = new Command(() => _main.ShowJoinRoom());

            // fake data for tests
            admin = selectedRoomID.ToString();
            ConnectedPlayers = new ObservableCollection<string>
            {
                "Amit",
                "Daniel",
                "Maya",
                "Noam",
                "A",
                "b",
                "cd",
                "Amit",
                "Daniel",
                "Maya",
            };

        }
    }
}
