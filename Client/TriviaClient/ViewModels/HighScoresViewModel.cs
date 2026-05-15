using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Input;
using TriviaClient.Utils;
using TriviaClient.ServerConnection;

namespace TriviaClient.ViewModels
{
    internal class HighScoresViewModel : ViewModelBase
    {
        private MainViewModel _main;
        public ICommand BackCommand { get; }
        private string _firstPlace = "";
        public string FirstPlace
        {
            get => _firstPlace;
            set => UpdateProperty(ref _firstPlace, value);
        }

        private string _secondPlace = "";
        public string SecondPlace
        {
            get => _secondPlace;
            set => UpdateProperty(ref _secondPlace, value);
        }

        private string _thirdPlace = "";
        public string ThirdPlace
        {
            get => _thirdPlace;
            set => UpdateProperty(ref _thirdPlace, value);
        }

        public HighScoresViewModel(MainViewModel main)
        {
            _main = main;
            BackCommand = new Command(() => _main.ShowMainMenu());
            GetHighScoreResponse highScoreResponse = _main.Communicator.SendRequest<EmptyRequest, GetHighScoreResponse>(CODES.HIGH_SCORE_REQUEST, new EmptyRequest());
            if (highScoreResponse.Status == Constants.FAIL)
            {
                System.Windows.MessageBox.Show("Could not get personal stats!");
                return;
            }
            FirstPlace = highScoreResponse.Statistics.Count > 0 ? highScoreResponse.Statistics[0] : "No score";
            SecondPlace = highScoreResponse.Statistics.Count > 1 ? highScoreResponse.Statistics[1] : "No score";
            ThirdPlace = highScoreResponse.Statistics.Count > 2 ? highScoreResponse.Statistics[2] : "No score";
        }
    }
}