using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace TriviaClient.ViewModels
{
    internal class GameViewModel : ViewModelBase
    {
        MainViewModel _mainViewModel;
        public GameViewModel(MainViewModel mainViewModel) 
        { 
            _mainViewModel = mainViewModel;
        }
    }
}
