using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Input;
using System.Xml.Serialization;
using TriviaClient.ServerConnection;
using TriviaClient.Utils;

namespace TriviaClient.ViewModels
{
    internal class RoomLobbyViewModel : ViewModelBase
    {
        private MainViewModel _main;
        public ICommand LeaveCommand { get; }
        public ICommand StartCommand { get; }
        private string _admin = "";
        public string Admin
        {
            get => _admin;
            set => UpdateProperty(ref _admin, value);
        }

        private bool _isAdmin;
        public bool IsAdmin
        {
            get => _isAdmin;
            set => UpdateProperty(ref _isAdmin, value);
        }
        public ObservableCollection<string> ConnectedPlayers { get; } = new ObservableCollection<string>();
        public RoomLobbyViewModel(MainViewModel main, uint selectedRoomID, bool isAdmin) 
        {
            _main = main;
            IsAdmin = isAdmin;
            LeaveCommand = new Command(LeaveRoom);
            StartCommand = new Command(StartGame);

            
            Thread updateRoomStatusThread = new Thread(UpdateRoomStatus);
            updateRoomStatusThread.IsBackground = true; // this is so that if the program wants ot exit the thread will be terminated instead of waiting for it
            updateRoomStatusThread.Start();
        }

        private bool _running = true;//keep the thread running or not
        public void LeaveRoom()
        {
            _running = false;

            EmptyRequest emptyRequest = new EmptyRequest();

            StatusResponse response;

            if (IsAdmin)
            {
                response = _main.Communicator.SendRequest<EmptyRequest, StatusResponse>(CODES.CLOSE_ROOM_REQUEST, emptyRequest);
            }
            else
            {
                response = _main.Communicator.SendRequest<EmptyRequest, StatusResponse>(CODES.LEAVE_ROOM_REQUEST, emptyRequest);
            }

            if (response.Status == Constants.FAIL)
            {
                MessageBox.Show("could not leave room!");
            }
            else
            {
                _main.ShowMainMenu();
            }
        }

        private void StartGame()
        {
            _running = false;

            EmptyRequest emptyRequest = new EmptyRequest();
            StatusResponse startGameResponse = _main.Communicator.SendRequest<EmptyRequest, StatusResponse>(CODES.START_GAME_REQUEST, emptyRequest);
            if (startGameResponse.Status == Constants.FAIL)
            {
                System.Windows.MessageBox.Show("Could not start game!");
            }
            else
            {
                GetRoomStateResponse getRoomStateResponse = _main.Communicator.SendRequest<EmptyRequest, GetRoomStateResponse>(CODES.GET_ROOM_STATE_REQUEST, emptyRequest);
                _main.ShowGame(getRoomStateResponse.AnswerTimeout, getRoomStateResponse.QuestionCount);//game screen
            }
        }

        public void UpdateRoomStatus()
        {
            while (_running)
            {
                EmptyRequest emptyRequest = new EmptyRequest();
                GetRoomStateResponse getRoomStateResponse = _main.Communicator.SendRequest<EmptyRequest, GetRoomStateResponse>(CODES.GET_ROOM_STATE_REQUEST, emptyRequest);
                Application.Current.Dispatcher.Invoke(() => //protect UI thread
                {
                    if (getRoomStateResponse.Players != null)
                    {
                        ConnectedPlayers.Clear();

                        bool first = true;

                        foreach (string player in getRoomStateResponse.Players)
                        {
                            if (first)
                            {
                                Admin = player;
                                first = false;
                            }
                            else
                            {
                                ConnectedPlayers.Add(player);
                            }
                        }
                    }
                });

                if (getRoomStateResponse.Status == Constants.FAIL)//room closed
                {
                    Application.Current.Dispatcher.Invoke(() =>
                    {
                        _running = false;
                        _main.ShowMainMenu();//back to main menu, room is closed
                        System.Windows.MessageBox.Show("Room closed by admin!");//show message that room is closed
                    });
                }
                else if (getRoomStateResponse.HasGameBegun)//game started
                {
                    Application.Current.Dispatcher.Invoke(() =>
                    {
                        _running = false;
                        _main.ShowGame(getRoomStateResponse.AnswerTimeout, getRoomStateResponse.QuestionCount);//game screen
                        System.Windows.MessageBox.Show("Game Started!");//show message that game has started
                    });
                }
                Thread.Sleep(3000);//check every 3 seconds
            }
        }
    }
}
