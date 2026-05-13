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

            GetPlayersInRoomRequest getPlayersInRoomRequest = new GetPlayersInRoomRequest();
            getPlayersInRoomRequest.RoomId = selectedRoomID;
            GetPlayersInRoomResponse getPlayersInRoomResponse = _main.Communicator.SendRequest<GetPlayersInRoomRequest, GetPlayersInRoomResponse>(CODES.GET_PLAYERS_IN_ROOM_REQUEST, getPlayersInRoomRequest);
            ConnectedPlayers = new ObservableCollection<string>();
            bool first = true;
            foreach (string player in getPlayersInRoomResponse.players)
            {
                if (first)
                {
                    admin = player;
                    first = false;
                }
                else
                {
                    ConnectedPlayers.Add(player);
                }
            }

        }
    }
}
