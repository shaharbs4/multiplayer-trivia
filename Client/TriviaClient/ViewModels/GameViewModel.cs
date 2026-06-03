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

        private int _selectedAnswer;
        public int SelectedAnswer
        {
            get => _selectedAnswer;
            set => UpdateProperty(ref _selectedAnswer, value);
        }
        public Command Answer1Command { get; }
        public Command Answer2Command { get; }
        public Command Answer3Command { get; }
        public Command Answer4Command { get; }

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

            SelectedAnswer = -1; // init to nothing selected

            Answer1Command = new Command(() => SelectAnswer(1));
            Answer2Command = new Command(() => SelectAnswer(2));
            Answer3Command = new Command(() => SelectAnswer(3));
            Answer4Command = new Command(() => SelectAnswer(4));
        }

        private void SelectAnswer(int answerNumber)
        {

        }
        private void SendSelectedAnswer() // called when timer ends
        {
            if (SelectedAnswer == -1)
            {
                // no answer was selected.
                return;
            }

            // else i send the server the answer
        }
    }
}