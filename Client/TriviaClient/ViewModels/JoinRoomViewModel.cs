using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using TriviaClient.Utils;

namespace TriviaClient.ViewModels
{
    internal class JoinRoomViewModel : ViewModelBase
    {

        MainViewModel _main;

        public JoinRoomViewModel(MainViewModel main)
        {
            _main = main;
        }
    }
}
