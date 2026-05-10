using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Controls;
using System.Windows.Input;
using TriviaClient.Utils;

namespace TriviaClient.ViewModels
{
    public class LoginViewModel : ViewModelBase
    {
        private MainViewModel _main;

        public LoginViewModel(MainViewModel main)
        {
            _main = main;
            LoginCommand = new Command(Login);
            GoToSignupCommand = new Command(() => _main.ShowSignup());
        }

        private string _username = "";
        private string _password = "";

        public string Username
        {
            get => _username;
            set => UpdateProperty(ref _username, value);
        }

        public string Password
        {
            get => _password;
            set => UpdateProperty(ref _password, value);
        }

        public ICommand LoginCommand { get; }
        public ICommand GoToSignupCommand { get; }

        private void Login()
        {
            System.Windows.MessageBox.Show("Logged in");
        }
    }
}