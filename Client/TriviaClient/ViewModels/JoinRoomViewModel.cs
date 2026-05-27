using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Input;
using TriviaClient.Utils;
using TriviaClient.ServerConnection;

namespace TriviaClient.ViewModels
{
    internal class JoinRoomViewModel : ViewModelBase
    {
        private MainViewModel _main;
        public ICommand BackCommand { get; }
        public ICommand RefreshCommand { get; }
        public ICommand JoinSelectedRoomCommand { get; }

        private RoomData? _selectedRoom;
        public RoomData? SelectedRoom
        {
            get => _selectedRoom;
            set => UpdateProperty(ref _selectedRoom, value);
        }

        public ObservableCollection<RoomData> Rooms { get; } = new ObservableCollection<RoomData>();
        public JoinRoomViewModel(MainViewModel main)
        {
            _main = main;
            BackCommand = new Command(() => _main.ShowMainMenu());
            RefreshCommand = new Command(() => _main.ShowJoinRoom());
            JoinSelectedRoomCommand = new Command(JoinRoom);

            Thread updateGetRoomsThread = new Thread(UpdateGetRoooms);
            updateGetRoomsThread.IsBackground = true;
            updateGetRoomsThread.Start();
            GetRoomsResponse getRoomsResponse = _main.Communicator.SendRequest<EmptyRequest, GetRoomsResponse>(CODES.GET_ROOMS_REQUEST, new EmptyRequest());
            foreach (RoomData roomData in getRoomsResponse.Rooms)
            {
                if (roomData.Status == Constants.FAIL) // only if the room in inactive he can join
                {
                    Rooms.Add(roomData);
                }
                
            }
        }

        public void UpdateGetRoooms()
        {

        }
        public void JoinRoom()
        {
            if (SelectedRoom != null) // only if he actually selected
            {
                // first he has to join the room
                JoinRoomRequest joinRoomRequest = new JoinRoomRequest();
                joinRoomRequest.RoomId = SelectedRoom.Id;
                StatusResponse joinRoomResponse = _main.Communicator.SendRequest<JoinRoomRequest, StatusResponse>(CODES.JOIN_ROOM_REQUEST, joinRoomRequest);
                if (joinRoomResponse.Status == Constants.FAIL)
                {
                    System.Windows.MessageBox.Show("Unable to join room! it is full!");
                }
                else
                {
                    _main.ShowRoomLobby(SelectedRoom.Id, false);
                }
            }
        }
    }
}
