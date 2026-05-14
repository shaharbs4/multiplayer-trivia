using Newtonsoft.Json.Linq;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Input;
using TriviaClient.ServerConnection;
using TriviaClient.Utils;

namespace TriviaClient.ViewModels
{
    internal class PersonalStatisticsViewModel : ViewModelBase
    {
        MainViewModel _main;
        public ICommand BackCommand { get; }
        private string _username;
        public string Username
        { 
            get => _username;
            set => UpdateProperty(ref _username, value);
        }
        private int _gamesPlayed;
        public int GamesPlayed
        {
            get => _gamesPlayed;
            set => UpdateProperty(ref _gamesPlayed, value);
        }

        private int _correctAnswers;
        public int CorrectAnswers
        {
            get => _correctAnswers;
            set => UpdateProperty(ref _correctAnswers, value);
        }

        private int _incorrectAnswers;
        public int IncorrectAnswers
        {
            get => _incorrectAnswers;
            set => UpdateProperty(ref _incorrectAnswers, value);
        }

        private double _averageAnswerTime;
        public double AverageAnswerTime
        {
            get => _averageAnswerTime;
            set => UpdateProperty(ref _averageAnswerTime, value);
        }

        private double _accuracy;
        public double Accuracy
        {
            get => _accuracy;
            set => UpdateProperty(ref _accuracy, value);
        }
        public PersonalStatisticsViewModel(MainViewModel main)
        { 
            _main = main;
            BackCommand = new Command(() => _main.ShowMainMenu());
            EmptyRequest empty = new EmptyRequest();
            GetPersonalStatsResponse getPersonalStatsResponse = _main.Communicator.SendRequest<EmptyRequest, GetPersonalStatsResponse>(CODES.GET_PERSONAL_STATS_REQUEST, empty);
            if (getPersonalStatsResponse.status == Constants.FAIL)
            {
                System.Windows.MessageBox.Show("Could not get personal stats!");
            }

            // reading in the same order as the server
            _username = getPersonalStatsResponse.statistics[0];
            int totalAnswered = int.Parse(getPersonalStatsResponse.statistics[1]);
            CorrectAnswers = int.Parse(getPersonalStatsResponse.statistics[2]);
            AverageAnswerTime = double.Parse(getPersonalStatsResponse.statistics[3]);
            GamesPlayed = int.Parse(getPersonalStatsResponse.statistics[4]);
            
            IncorrectAnswers = totalAnswered - CorrectAnswers;
            
            Accuracy = (double)CorrectAnswers / totalAnswered;
            Accuracy= Math.Round(Accuracy, 4); // not to show an overly precise acccuracy                
           

        }
    }
}
