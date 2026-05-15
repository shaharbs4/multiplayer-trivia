using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using TriviaClient.Utils;
using System.Windows.Input;
using TriviaClient.ServerConnection;

namespace TriviaClient.ViewModels
{
    internal class SignupViewModel: ViewModelBase
    {
        private MainViewModel _main;
        public ICommand SignupCommand { get; }
        public ICommand BackCommand { get; }

        public SignupViewModel(MainViewModel main)
        {
            _main = main;
            BackCommand = new Command(() => _main.ShowLogin());
            SignupCommand = new Command(SignUp);
        }

        private string _username = "";
        private string _password = "";
        private string _email = "";

        public string Username
        {
            get => _username;
            set
            {
                UpdateProperty(ref _username, value);
            }
        }

        public string Password
        {
            get => _password;
            set
            {
                UpdateProperty(ref _password, value);
            }
        }

        public string Email
        {
            get => _email;
            set
            {
                UpdateProperty(ref _email, value);
            }
        }



        private void SignUp()
        {
            SignupRequest signupRequest = new SignupRequest();
            signupRequest.Username = _username;
            signupRequest.Password = _password;
            signupRequest.Email = _email;
            StatusResponse signUpResponse = _main.Communicator.SendRequest<SignupRequest, StatusResponse>(CODES.SIGNUP_REQUEST, signupRequest);
            if (signUpResponse.Status == Constants.FAIL)
            {
                System.Windows.MessageBox.Show("Could not signup");
            }
            else
            {
                _main.ShowMainMenu();
            }
        }
    }
}
