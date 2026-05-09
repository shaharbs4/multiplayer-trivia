using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using TriviaClient.Utils;
using System.Windows.Input;

namespace TriviaClient.ViewModels
{
    internal class SignupViewModel: ViewModelBase
    {
        private MainViewModel _main;

        public SignupViewModel(MainViewModel main)
        {
            _main = main;
            BackCommand = new Command(() => _main.ShowLogin());
            SignupCommand = new Command(ExecuteSignup);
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

        public ICommand SignupCommand { get; }
        public ICommand BackCommand { get; }

        private void ExecuteSignup()
        {
            System.Windows.MessageBox.Show("Signed up");
        }

        private void ExecuteBack()
        {
            // Logic to navigate back to the login screen
        }
    }
}
