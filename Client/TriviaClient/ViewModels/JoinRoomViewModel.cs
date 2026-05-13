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
        public ObservableCollection<RoomData> Rooms { get; }
        public JoinRoomViewModel(MainViewModel main)
        {
            _main = main;
            BackCommand = new Command(() => _main.ShowMainMenu());
            RefreshCommand = new Command(Refresh);
            JoinSelectedRoomCommand = new Command(JoinRoom);

            // fake data for test
            Rooms = new ObservableCollection<RoomData>
            {
                new RoomData(1, "Cyber Trivia", 5, 10, 30, true),
                new RoomData(2, "Brain Battle", 4, 8, 25, true),
                new RoomData(3, "Quiz Masters", 6, 12, 20, true),
                new RoomData(4, "Funny Questions", 3, 7, 15, true),
                new RoomData(5, "General Knowledge", 8, 15, 30, true)
            };
        }

        public void Refresh()
        {
            _main.ShowJoinRoom();
            //System.Windows.MessageBox.Show("refresh not implemented yet!");// will be replaced with refresh implementation
        }

        public void JoinRoom()
        {
            _main.ShowRoomLobby();
        }
    }
}
