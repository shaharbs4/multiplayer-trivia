using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Input;
using TriviaClient.Utils;
using System.Timers;
using System.Diagnostics;
using System.Threading;
using TriviaClient.ServerConnection;
using Newtonsoft.Json.Linq;

namespace TriviaClient.ViewModels
{
    internal class GameViewModel : ViewModelBase
    {
        private MainViewModel _mainViewModel;

        private string _questionProgress = "";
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

        private string _questionText = "";
        public string QuestionText
        {
            get => _questionText;
            set => UpdateProperty(ref _questionText, value);
        }

        private string _answer1 = "";
        public string Answer1
        {
            get => _answer1;
            set => UpdateProperty(ref _answer1, value);
        }

        private string _answer2 = "";
        public string Answer2
        {
            get => _answer2;
            set => UpdateProperty(ref _answer2, value);
        }

        private string _answer3 = "";
        public string Answer3
        {
            get => _answer3;
            set => UpdateProperty(ref _answer3, value);
        }

        private string _answer4 = "";
        public string Answer4
        {
            get => _answer4;
            set => UpdateProperty(ref _answer4, value);
        }

        private string _answer1Color = "";
        public string Answer1Color
        {
            get => _answer1Color;
            set => UpdateProperty(ref _answer1Color, value);
        }

        private string _answer2Color = "";
        public string Answer2Color
        {
            get => _answer2Color;
            set => UpdateProperty(ref _answer2Color, value);
        }

        private string _answer3Color = "";
        public string Answer3Color
        {
            get => _answer3Color;
            set => UpdateProperty(ref _answer3Color, value);
        }

        private string _answer4Color = "";
        public string Answer4Color
        {
            get => _answer4Color;
            set => UpdateProperty(ref _answer4Color, value);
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
        private uint _correctAnswer;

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
            SelectedAnswer = 67; // init to nothing selected

            ResetAnswerColors();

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
                Answer1 = question.Answers[0][1].ToString();
                Answer2 = question.Answers[1][1].ToString();
                Answer3 = question.Answers[2][1].ToString();
                Answer4 = question.Answers[3][1].ToString();
            }
        }
        private void UpdateQuestionProgress()
        {
            QuestionProgress = $"Question {CurrentQuestionNumber} / {QuestionsCount}";
        }

        private void SelectAnswer(uint answerNumber)
        {
            SelectedAnswer = answerNumber;
            ResetAnswerColors();

            switch (answerNumber)
            {
                case 1: Answer1Color = "#7A2CF3"; break;
                case 2: Answer2Color = "#7A2CF3"; break;
                case 3: Answer3Color = "#7A2CF3"; break;
                case 4: Answer4Color = "#7A2CF3"; break;
            }
        }
        private void UpdateTimer(object sender, ElapsedEventArgs e)
        {
            Application.Current.Dispatcher.Invoke(() =>
            {
                TimeLeft--;
            });
            if (TimeLeft == 0)
            {
                SubmitAnswer();
            }
        }
        private async void SubmitAnswer()
        {

            secTimer.Stop();
            stopwatch.Stop();
            SendSelectedAnswer();

            long remainingMs = (long)((TimePerQuestion + 0.5) * 1000) - stopwatch.ElapsedMilliseconds;
            await Task.Delay((int)remainingMs); // wait until the total time for question is up (+0.5 sec) before loading the next question, so that user has time to see the correct answer colors
            //load next question
            EmptyRequest emptyRequest = new EmptyRequest();
                GetQuestionResponse question = _mainViewModel.Communicator.SendRequest<EmptyRequest, GetQuestionResponse>(CODES.GET_QUESTION_REQUEST, emptyRequest);
                if (question.Status == Constants.SUCCESS)
                {
                    QuestionText = question.Question;
                    Answer1 = question.Answers[0][1].ToString();
                    Answer2 = question.Answers[1][1].ToString();
                    Answer3 = question.Answers[2][1].ToString();
                    Answer4 = question.Answers[3][1].ToString();
                    Debug.WriteLine($"[STATS] Question loaded. Answer IDs from server: " +
                    $"A1={question.Answers[0][0]}, A2={question.Answers[1][0]}, " +
                    $"A3={question.Answers[2][0]}, A4={question.Answers[3][0]}");
            }
                // lots of resetting
                TimeLeft = TimePerQuestion;
                CurrentQuestionNumber++;
                if (CurrentQuestionNumber > QuestionsCount || question.Status == Constants.FAIL) // game over!!!!
                {
                    Debug.WriteLine("[STATS] Game over - about to request results");  // ← add this
                    EmptyRequest empty = new EmptyRequest();
                    GetGameResultsResponse gameResultsResponse = _mainViewModel.Communicator.SendRequest<EmptyRequest, GetGameResultsResponse>(CODES.GET_GAME_RESULTS_REQUEST, empty);
                    _mainViewModel.ShowGameResult(gameResultsResponse.Results);
                    return; // so that timer and everything else doesn't reset for a non existing next question
            }
                UpdateQuestionProgress();
                SelectedAnswer = 67; // unselect all answers
                ResetAnswerColors();
                secTimer.Start();
                stopwatch.Restart();            
        }
        private void SendSelectedAnswer() 
        {

            SubmitAnswerRequest request = new SubmitAnswerRequest();
            request.AnswerId = SelectedAnswer;
            request.AnswerTime = stopwatch.ElapsedMilliseconds / 1000;
            SubmitAnswerResponse response = _mainViewModel.Communicator.SendRequest<SubmitAnswerRequest, SubmitAnswerResponse>(CODES.SUBMIT_ANSWER_REQUEST, request);
            _correctAnswer = response.CorrectAnswerId;
            ShowAnswerColors(response.CorrectAnswerId);
        }

        private void ResetAnswerColors()
        {
            Answer1Color = "#1E1E2E";
            Answer2Color = "#1E1E2E";
            Answer3Color = "#1E1E2E";
            Answer4Color = "#1E1E2E";
        }

        private void ShowAnswerColors(uint correctAnswerId)
        {
            Answer1Color = GetColor(1, correctAnswerId);
            Answer2Color = GetColor(2, correctAnswerId);
            Answer3Color = GetColor(3, correctAnswerId);
            Answer4Color = GetColor(4, correctAnswerId);
        }

        private string GetColor(uint option, uint correct)
        {
            if (option == correct)
                return "#00C853"; // green

            if (option == SelectedAnswer)
                return "#D50000"; // user wrong answer

            return "#1E1E2E"; // default
        }
    }
}