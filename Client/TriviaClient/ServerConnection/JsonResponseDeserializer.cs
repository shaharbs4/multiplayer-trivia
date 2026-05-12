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
        public T DeserializeResponse<T>(byte[] responseBytes)
        {
            byte[] lengthBytes = new byte[4];
            Array.Copy(responseBytes, 1, lengthBytes, 0, 4);
            Array.Reverse(lengthBytes);// match the server order
            int length = BitConverter.ToInt32(lengthBytes, 0);

            byte[] jsonBytes = new byte[length];
            Array.Copy(responseBytes, 5, jsonBytes, 0, length);

            // Convert the JSON bytes to a string and deserialize it into an object of type T
            string jsonString = Encoding.UTF8.GetString(jsonBytes);
            var result = JsonConvert.DeserializeObject<T>(jsonString);
            if (result is null)
                throw new InvalidOperationException("Deserialization returned null.");

            return result;
        }
    }
}