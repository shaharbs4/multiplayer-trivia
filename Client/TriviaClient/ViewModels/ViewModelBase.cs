using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Text;
using System.Threading.Tasks;

namespace TriviaClient.ViewModels
{
    public class ViewModelBase : INotifyPropertyChanged
    {
        public event PropertyChangedEventHandler? PropertyChanged;

        /// <summary>
        /// Notifies program that a property has been changed.
        /// </summary>
        /// <param name="name">Property name (inferred by compiler).</param>
        protected void OnPropertyChanged([CallerMemberName] string? name = null)
        {
            PropertyChanged?.Invoke(this, new PropertyChangedEventArgs(name));
        }

        /// <summary>
        /// Updates a field-based property's value and notifies program.
        /// </summary>
        /// <typeparam name="T">Property type.</typeparam>
        /// <param name="field">Reference to field to change.</param>
        /// <param name="value">New value for field.</param>
        /// <param name="name">Property name (inferred by compiler).</param>
        protected void UpdateProperty<T>(ref T field, T value, [CallerMemberName] string? name = null)
        {
            field = value;
            OnPropertyChanged(name);
        }
    }
}
