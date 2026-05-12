using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace TriviaClient.ViewModels
{
    internal class PersonalStatisticsViewModel : ViewModelBase
    {
        MainViewModel _main;
        public PersonalStatisticsViewModel(MainViewModel main)
        { 
            _main = main;
        }
    }
}
