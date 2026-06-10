using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Input;
using TriviaClient.Utils;
using System.Timers;
using System.Diagnostics;
using System.Threading;
using TriviaClient.ServerConnection;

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

        private uint _selectedAnswer;
        public uint SelectedAnswer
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
        public Command SubmitCommand { get; }
        public Command Answer1Command { get; }
        public Command Answer2Command { get; }
        public Command Answer3Command { get; }
        public Command Answer4Command { get; }
        public uint TimePerQuestion { get; set; }

        private System.Timers.Timer secTimer;
        private Stopwatch stopwatch;
        public GameViewModel(MainViewModel mainViewModel, uint timePerQuestion, uint numOfQuestion)
        {
            _mainViewModel = mainViewModel;
            CurrentQuestionNumber = 1;
            QuestionsCount = numOfQuestion; // max questions
            UpdateQuestionProgress();
            TimePerQuestion = timePerQuestion;
            TimeLeft = TimePerQuestion;

            QuestionText = "What is the capital city of France?";

            Answer1 = "Berlin";
            Answer2 = "Madrid";
            Answer3 = "Paris";
            Answer4 = "Rome";

            SelectedAnswer = 67; // init to nothing selected

            Answer1Command = new Command(() => SelectAnswer(1));
            Answer2Command = new Command(() => SelectAnswer(2));
            Answer3Command = new Command(() => SelectAnswer(3));
            Answer4Command = new Command(() => SelectAnswer(4));
            SubmitCommand = new Command(SubmitAnswer);

            // 1. Initialize the timers
            secTimer = new System.Timers.Timer(1000);
            // 2. Hook up the Elapsed event for the timer
            secTimer.Elapsed += UpdateTimer;
            // 3. Set to true for repeating, false for a one-time event
            secTimer.AutoReset = true;
            // 4. Start the timer
            secTimer.Start();
            // 5. start the stopwatch
            stopwatch = Stopwatch.StartNew();

            // loading question
            EmptyRequest emptyRequest = new EmptyRequest();
            GetQuestionResponse question = _mainViewModel.Communicator.SendRequest<EmptyRequest, GetQuestionResponse>(CODES.GET_QUESTION_REQUEST, emptyRequest);
            if (question.Status == Constants.SUCCESS)
            {
                QuestionText = question.Question;
                Answer1 = question.Answers.ContainsKey(1) ? question.Answers[1] : "";
                Answer2 = question.Answers.ContainsKey(2) ? question.Answers[2] : "";
                Answer3 = question.Answers.ContainsKey(3) ? question.Answers[3] : "";
                Answer4 = question.Answers.ContainsKey(4) ? question.Answers[4] : "";
            }
        }
        private void UpdateQuestionProgress()
        {
            QuestionProgress = $"Question {CurrentQuestionNumber} / {QuestionsCount}";
        }

        private void SelectAnswer(uint answerNumber)
        {
            SelectedAnswer = answerNumber;
        }
        private void UpdateTimer(object sender, ElapsedEventArgs e)
        {
            TimeLeft--;
            if (TimeLeft == 0)
            {
                SubmitAnswer();
            }
        }
        private void SubmitAnswer()
        {
                secTimer.Stop();
                stopwatch.Stop();
                SendSelectedAnswer();

                //load next question
                EmptyRequest emptyRequest = new EmptyRequest();
                GetQuestionResponse question = _mainViewModel.Communicator.SendRequest<EmptyRequest, GetQuestionResponse>(CODES.GET_QUESTION_REQUEST, emptyRequest);
                if (question.Status == Constants.SUCCESS)
                {
                    QuestionText = question.Question;
                    Answer1 = question.Answers.ContainsKey(1) ? question.Answers[1] : "";
                    Answer2 = question.Answers.ContainsKey(2) ? question.Answers[2] : "";
                    Answer3 = question.Answers.ContainsKey(3) ? question.Answers[3] : "";
                    Answer4 = question.Answers.ContainsKey(4) ? question.Answers[4] : "";
                }
                TimeLeft = TimePerQuestion;
                CurrentQuestionNumber++;
                UpdateQuestionProgress();
                SelectedAnswer = 67; // unselect all answers
                secTimer.Start();
                stopwatch.Restart();            
        }
        private void SendSelectedAnswer() 
        {

            SubmitAnswerRequest request = new SubmitAnswerRequest();
            request.AnswerId = SelectedAnswer;
            request.AnswerTime = stopwatch.ElapsedMilliseconds / 1000;
            SubmitAnswerResponse response = _mainViewModel.Communicator.SendRequest<SubmitAnswerRequest, SubmitAnswerResponse>(CODES.SUBMIT_ANSWER_REQUEST, request);
            // TODO show if answer is correct
        }
    }
}