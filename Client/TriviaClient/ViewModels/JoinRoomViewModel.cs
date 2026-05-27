using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Input;
using TriviaClient.Utils;
using TriviaClient.ServerConnection;
using System.Windows;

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
        private bool _running = true;

        public ObservableCollection<RoomData> Rooms { get; } = new ObservableCollection<RoomData>();
        public JoinRoomViewModel(MainViewModel main)
        {
            _main = main;
            BackCommand = new Command(() => { _main.ShowMainMenu(); _running = false; }); // back command turns of running so that the upddating thread stops working
            RefreshCommand = new Command(() => _main.ShowJoinRoom());
            JoinSelectedRoomCommand = new Command(JoinRoom);

            Thread updateGetRoomsThread = new Thread(UpdateGetRoooms);
            updateGetRoomsThread.IsBackground = true;
            updateGetRoomsThread.Start();
        }

        public void UpdateGetRoooms()
        {
            while (_running)
            {
                GetRoomsResponse getRoomsResponse = _main.Communicator.SendRequest<EmptyRequest, GetRoomsResponse>(CODES.GET_ROOMS_REQUEST, new EmptyRequest());
                Application.Current.Dispatcher.Invoke(() =>
                {
                    Rooms.Clear();
                    foreach (RoomData roomData in getRoomsResponse.Rooms)
                    {
                        if (roomData.Status == Constants.FAIL) // only if the room in inactive he can join
                        {
                            Rooms.Add(roomData);
                        }
                    }
                });

                Thread.Sleep(3000); // updates every 3 seconds
            }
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
                    _running = false; // updating thread will stop
                    _main.ShowRoomLobby(SelectedRoom.Id, false);
                }
            }
        }
    }
}
