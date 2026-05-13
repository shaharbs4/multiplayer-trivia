using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Input;
using TriviaClient.Utils;


namespace TriviaClient.ViewModels
{
    internal class JoinRoomViewModel : ViewModelBase
    {
        private MainViewModel _main;
        public ICommand BackCommand { get; }
        public ICommand RefreshCommand { get; }
        public ICommand JoinSelectedRoomCommand { get; }

        private RoomDisplay? _selectedRoom;
        public RoomDisplay? SelectedRoom
        {
            get => _selectedRoom;
            set => UpdateProperty(ref _selectedRoom, value);
        }
        public ObservableCollection<RoomDisplay> Rooms { get; }
        public JoinRoomViewModel(MainViewModel main)
        {
            _main = main;
            BackCommand = new Command(() => _main.ShowMainMenu());
            RefreshCommand = new Command(Refresh);
            JoinSelectedRoomCommand = new Command(JoinRoom);

            // fake data for test
            Rooms = new ObservableCollection<RoomDisplay>
            {
                new RoomDisplay(1, "Cyber Trivia", 5, 10, 30, true),
                new RoomDisplay(2, "Brain Battle", 4, 8, 25, true),
                new RoomDisplay(3, "Quiz Masters", 6, 12, 20, true),
                new RoomDisplay(4, "Funny Questions", 3, 7, 15, true),
                new RoomDisplay(5, "General Knowledge", 8, 15, 30, true)
            };
        }

        public void Refresh()
        {
            System.Windows.MessageBox.Show("refresh not implemented yet!");// will be replaced with refresh implementation
        }

        public void JoinRoom()
        {
            _main.ShowRoomLobby();
        }
    }
}
