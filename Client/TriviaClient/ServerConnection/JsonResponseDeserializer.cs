using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace TriviaClient.ServerConnection
{
    internal class JsonResponseDeserializer
    {
        public T DeserializeResponse<T>(byte[] responseBytes)
        {
            byte[] lengthBytes =
                new byte[4];

            Array.Copy(
                responseBytes,
                1,
                lengthBytes,
                0,
                4
            );

            Array.Reverse(lengthBytes);

            int length =
                BitConverter.ToInt32(
                    lengthBytes,
                    0
                );

        }
    }
