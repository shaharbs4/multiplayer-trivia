using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using TriviaClient.Utils;

namespace TriviaClient.ViewModels
{
    internal class RoomLobbyViewModel : ViewModelBase
    {
        private MainViewModel _main;
        public RoomLobbyViewModel(MainViewModel main) 
        {
            _main = main;
        }
    }
}
