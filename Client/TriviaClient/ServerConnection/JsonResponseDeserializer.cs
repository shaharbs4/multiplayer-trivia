using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using Newtonsoft.Json;

namespace TriviaClient.ServerConnection
{
    internal class JsonResponseDeserializer
    {
        public static T DeserializeResponse<T>(byte[] jsonBytes)
        {
            // Convert the JSON bytes to a string and deserialize it into an object of type T
            string jsonString = Encoding.UTF8.GetString(jsonBytes);
            var result = JsonConvert.DeserializeObject<T>(jsonString);
            if (result is null)
                throw new InvalidOperationException("Deserialization returned null.");

            return result;
        }
    }
}