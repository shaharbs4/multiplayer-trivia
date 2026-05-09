using System.Windows.Input;

namespace TriviaClient.Utils
{
    /// <summary>
    /// Represents a command that can be run.
    /// Accepts a simple function (with no args) in the constructor.
    /// </summary>
    public class Command : ICommand
    {
        private readonly Action _func;

        public Command(Action func)
        {
            _func = func;
        }

        public bool CanExecute(object? parameter)
        {
            return true;
        }

        public void Execute(object? parameter)
        {
            _func();
        }

        public event EventHandler? CanExecuteChanged
        {
            add => CommandManager.RequerySuggested += value;
            remove => CommandManager.RequerySuggested -= value;
        }
    }
}
