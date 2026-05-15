using Newtonsoft.Json;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace TriviaClient.ServerConnection
{
    internal class JsonRequestSerializer
    {
        public static byte[] SerializeRequest<T>(CODES code, T request)
        {
            string json = JsonConvert.SerializeObject(request);
            byte[] jsonBytes = Encoding.UTF8.GetBytes(json);

            int length = jsonBytes.Length;

            byte[] buffer = new byte[1 + 4 + length];
            buffer[0] = (byte)(code);

            byte[] lengthBytes = BitConverter.GetBytes(length);
            Array.Reverse(lengthBytes);// Ensure server order

            Array.Copy(lengthBytes, 0, buffer, 1, 4);// Copy the length bytes to the buffer
            Array.Copy(jsonBytes, 0, buffer, 5, length);// Copy the JSON bytes to the buffer

            return buffer;
        }
    }
}
