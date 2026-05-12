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
        public HighScoresViewModel(MainViewModel main) 
        {
            _main = main;
        }
    }
}
