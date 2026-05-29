using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Input;
using TriviaClient.Utils;

namespace TriviaClient.ViewModels
{
    internal class GameViewModel : ViewModelBase
    {
        private MainViewModel _mainViewModel;

        private string _questionProgressText;
        public string QuestionProgressText
        {
            get => _questionProgressText;
            set => UpdateProperty(ref _questionProgressText, value);
        }

        private string _timerText;
        public string TimerText
        {
            get => _timerText;
            set => UpdateProperty(ref _timerText, value);
        }

        private string _questionText;
        public string QuestionText
        {
            get => _questionText;
            set => UpdateProperty(ref _questionText, value);
        }

        private string _answer1;
        public string Answer1
        {
            get => _answer1;
            set => UpdateProperty(ref _answer1, value);
        }

        private string _answer2;
        public string Answer2
        {
            get => _answer2;
            set => UpdateProperty(ref _answer2, value);
        }

        private string _answer3;
        public string Answer3
        {
            get => _answer3;
            set => UpdateProperty(ref _answer3, value);
        }

        private string _answer4;
        public string Answer4
        {
            get => _answer4;
            set => UpdateProperty(ref _answer4, value);
        }

        public Command AnswerCommand { get; }

        public GameViewModel(MainViewModel mainViewModel)
        {
            _mainViewModel = mainViewModel;

            QuestionProgressText = "Question 4 / 10";
            TimerText = "12s";

            QuestionText = "What is the capital city of France?";

            Answer1 = "Berlin";
            Answer2 = "Madrid";
            Answer3 = "Paris";
            Answer4 = "Rome";

            AnswerCommand = new Command(SendAnswer);
        }

        private void SendAnswer(/*object parameter*/)
        {
            //string answerNumberText = parameter.ToString();

            //int answerNumber = int.Parse(answerNumberText);
        }
    }
}