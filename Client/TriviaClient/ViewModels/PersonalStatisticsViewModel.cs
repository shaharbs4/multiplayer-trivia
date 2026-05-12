using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Input;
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
            _username = "Amiti";
            GamesPlayed = 12;
            CorrectAnswers = 64;
            IncorrectAnswers = 21;
            AverageAnswerTime = 7.3;
            Accuracy = 75.3; BackCommand = new Command(() => _main.ShowMainMenu());
        }
    }
}
