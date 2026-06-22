using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Globalization;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Input;
using TriviaClient.ServerConnection;
using TriviaClient.Utils;

namespace TriviaClient.ViewModels
{
    internal class GameResultViewModel : ViewModelBase
    {
        MainViewModel _main;
        public ICommand BackCommand { get; }

        private  PlayerResults? _playerResults;
        public PlayerResults? PlayerResults
        {
            get => _playerResults;
            set => UpdateProperty(ref _playerResults, value);
        }
        public ObservableCollection<PlayerResults> Results { get; } = new ObservableCollection<PlayerResults>();
        public GameResultViewModel(MainViewModel main, List<PlayerResults> playerResults)
        {
            _main = main;
            BackCommand = new Command(() => _main.ShowMainMenu());

            
            foreach (PlayerResults playerResult in playerResults.OrderByDescending(p => p.Score))
            {
                Results.Add(playerResult);
            }
            for (int i = 0; i < Results.Count; i++)
            {
                Results[i].Rank = i + 1;
            }

            // leaving game to reset handler and server
            EmptyRequest empty = new EmptyRequest();
            StatusResponse leaveGame = _main.Communicator.SendRequest<EmptyRequest, StatusResponse>(CODES.LEAVE_GAME_REQUEST, empty);
        }
    }
}
