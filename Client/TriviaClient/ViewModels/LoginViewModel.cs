using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Controls;
using System.Windows.Input;
using TriviaClient.Utils;
using TriviaClient.ServerConnection;

namespace TriviaClient.ViewModels
{
    public class LoginViewModel : ViewModelBase
    {
        private MainViewModel _main;
        public ICommand LoginCommand { get; }
        public ICommand GoToSignupCommand { get; }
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

        private void Login()
        {
            //LoginRequest loginRequest = new LoginRequest();
            //loginRequest.Username = _username;
            //loginRequest.Password = _password;
            //StatusResponse loginResponse = _main.Communicator.SendRequest<LoginRequest, StatusResponse>(CODES.LOGIN_REQUEST, loginRequest);
            //if (loginResponse.status == Constants.FAIL)
            //{
            //    System.Windows.MessageBox.Show("Could not log in");
            //}
            //else
            //{
            //    _main.ShowMainMenu();
            //}
            _main.ShowMainMenu();
        }


    }
}