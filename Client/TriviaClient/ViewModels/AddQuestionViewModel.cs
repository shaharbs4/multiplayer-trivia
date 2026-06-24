using System;
using System.Collections.Generic;
using System.DirectoryServices.ActiveDirectory;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Input;
using TriviaClient.ServerConnection;
using TriviaClient.Utils;

namespace TriviaClient.ViewModels
{
    internal class AddQuestionViewModel : ViewModelBase
    {
        MainViewModel _main;
        public ICommand BackCommand { get; }
        public ICommand AddQuestionCommand { get; }

        public AddQuestionViewModel(MainViewModel main)
        {
            _main = main;
            BackCommand = new Command(() => _main.ShowMainMenu());
            AddQuestionCommand = new Command(AddQuestion);
        }

        private string _questionText = "";
        public string QuestionText
        {
            get => _questionText;
            set => UpdateProperty(ref _questionText, value);
        }

        private string _correctAnswer = "";
        public string CorrectAnswer
        {
            get => _correctAnswer;
            set => UpdateProperty(ref _correctAnswer, value);
        }

        private string _wrongAnswer1 = "";
        public string WrongAnswer1
        {
            get => _wrongAnswer1;
            set => UpdateProperty(ref _wrongAnswer1, value);
        }

        private string _wrongAnswer2 = "";
        public string WrongAnswer2
        {
            get => _wrongAnswer2;
            set => UpdateProperty(ref _wrongAnswer2, value);
        }

        private string _wrongAnswer3 = "";
        public string WrongAnswer3
        {
            get => _wrongAnswer3;
            set => UpdateProperty(ref _wrongAnswer3, value);
        }

        private void AddQuestion()
        {
            AddQuestionRequest addQuestionRequest = new AddQuestionRequest
            {
                Question = QuestionText,
                Answers = new List<string> { CorrectAnswer, WrongAnswer1, WrongAnswer2, WrongAnswer3 },
                CorrectAnswerId = 0 // Assuming the first answer is the correct one
            };
            StatusResponse response = _main.Communicator.SendRequest<AddQuestionRequest, StatusResponse>(CODES.ADD_QUESTION_REQUEST, addQuestionRequest);
            if (response.Status == Constants.SUCCESS)
            {
                _main.ShowMainMenu();
                System.Windows.MessageBox.Show("Question added successfully!");
            }
            else
            {
                System.Windows.MessageBox.Show("Unable to add question!");

            }
        }
    }
}
