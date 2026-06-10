using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Input;
using TriviaClient.Utils;
using System.Timers;
using System.Threading;

namespace TriviaClient.ViewModels
{
    internal class GameViewModel : ViewModelBase
    {
        private MainViewModel _mainViewModel;

        private string _questionProgress;
        public string QuestionProgress
        {
            get => _questionProgress;
            set => UpdateProperty(ref _questionProgress, value);
        }

        private uint _timeLeft;
        public uint TimeLeft
        {
            get => _timeLeft;
            set => UpdateProperty(ref _timeLeft, value);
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
        private uint _currentQuestionNumber;
        public uint CurrentQuestionNumber
        {
            get => _currentQuestionNumber;
            set => UpdateProperty(ref _currentQuestionNumber, value);
        }
        private uint _questionsCount;
        public uint QuestionsCount
        {
            get => _questionsCount;
            set => UpdateProperty(ref _questionsCount, value);
        }
        public Command Answer1Command { get; }
        public Command Answer2Command { get; }
        public Command Answer3Command { get; }
        public Command Answer4Command { get; }

        private System.Timers.Timer aTimer;
        public GameViewModel(MainViewModel mainViewModel, uint timePerQuestion, uint numOfQuestion)
        {
            _mainViewModel = mainViewModel;
            CurrentQuestionNumber = 1;
            QuestionsCount = numOfQuestion; // max questions
            UpdateQuestionProgress();
            TimeLeft = timePerQuestion;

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

            // 1. Initialize the timer with a 2-second interval (2000 milliseconds)
            aTimer = new System.Timers.Timer(1000);
            // 2. Hook up the Elapsed event for the timer
            aTimer.Elapsed += UpdateTimer;

            // 3. Set to true for repeating, false for a one-time event
            aTimer.AutoReset = true;

            // 4. Start the timer
            aTimer.Start();
            
        }
        private void UpdateQuestionProgress()
        {
            QuestionProgress = $"Question {CurrentQuestionNumber} / {QuestionsCount}";
        }

        private void SelectAnswer(int answerNumber)
        {
            SelectedAnswer = answerNumber;
        }
        private void UpdateTimer(object sender, ElapsedEventArgs e)
        {
            //System.Windows.MessageBox.Show("func called");
            TimeLeft--;
            if (TimeLeft == 0)
            {
                Console.WriteLine("Timer ended");
                aTimer.Stop();
                aTimer.Dispose();
                SendSelectedAnswer();

                ////later: load next question here
                //TimeLeft = 10;
                //SelectedAnswer = -1;

                //aTimer.Start();
            }
        }
        private void SendSelectedAnswer() 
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