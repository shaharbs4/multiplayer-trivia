using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace TriviaClient.ViewModels
{
    internal class HighScoresViewModel : ViewModelBase
    {
        private MainViewModel _main;

        private string _firstPlace;
        public string FirstPlace
        {
            get => _firstPlace;
            set => UpdateProperty(ref _firstPlace, value);
        }

        private string _secondPlace;
        public string SecondPlace
        {
            get => _secondPlace;
            set => UpdateProperty(ref _secondPlace, value);
        }

        private string _thirdPlace;
        public string ThirdPlace
        {
            get => _thirdPlace;
            set => UpdateProperty(ref _thirdPlace, value);
        }

        public HighScoresViewModel(MainViewModel main)
        {
            _main = main;

            FirstPlace = "Amit - 1500 points";
            SecondPlace = "Noa - 1200 points";
            ThirdPlace = "Daniel - 900 points";
        }
    }
}