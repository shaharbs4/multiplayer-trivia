using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Net.Sockets;
using System.Text;
using System.Threading.Tasks;

namespace TriviaClient.ServerConnection
{
    internal class Communicator
    {
        private JsonRequestSerializer _jsonRequestSerializer;
        private JsonResponseDeserializer _jsonResponseDeserializer;
        private TcpClient _tcpClient;
        private NetworkStream _serverStream;
        public Communicator(string ip, int port)
        {
            _tcpClient = new TcpClient();
            // server connection test. error messsages explain.
            try
            {
                var connectTask = _tcpClient.ConnectAsync(ip, port);
                if (!connectTask.Wait(TimeSpan.FromSeconds(10)))
                {
                    _tcpClient.Close();
                    System.Windows.MessageBox.Show("Could not connect to the server. it took too long.");
                    throw new IOException("connection timed out.");
                }
            }
            catch (AggregateException) // regular exception doesn't work
            {
                _tcpClient.Close();
                System.Windows.MessageBox.Show("Could not connect to the server. please start the server first.");
                throw new IOException("server not run.");
            }
            _serverStream = _tcpClient.GetStream();

            _jsonRequestSerializer = new JsonRequestSerializer();
            _jsonResponseDeserializer = new JsonResponseDeserializer();
        }

        ~Communicator()
        {
            _tcpClient.Close();
            _serverStream.Close();
        }
        /// <summary>
        /// Sends a request to the server using the specified code and request data, and returns the deserialized
        /// response as the correct object he asked for (or error response).
        /// </summary>
        /// <remarks>The method serializes the request object, sends it to the server, and waits for a
        /// response. If the server returns an error response a message boxx is poped and an exception is thrown containing the
        /// error message.</remarks>
        /// <typeparam name="Treq">The type of the request object to be serialized and sent to the server.</typeparam>
        /// <typeparam name="Tres">The type of the response object to be deserialized and returned.</typeparam>
        /// <param name="code">The operation code that identifies the type of request to send to the server.</param>
        /// <param name="request">The request data to be serialized and sent to the server. </param>
        /// <returns>The deserialized response object of type <typeparamref name="Tres"/> received from the server.</returns>
        /// <exception cref="IOException">Thrown if the server responds with an error message. and a message box is shown.</exception>
        public Tres SendRequest<Treq,Tres>(CODES code, Treq request)
        {
            byte[] serializedRequest = _jsonRequestSerializer.SerializeRequest<Treq>(code, request); // Serializing the reuqest
            _serverStream.Write(serializedRequest, 0, serializedRequest.Length); // senidng the reuqest

            byte[] header = ReadExactly(5); // contains code and size
            CODES responseCode = (CODES)header[0];

            byte[] lengthBytes = new byte[4];
            Array.Copy(header, 1, lengthBytes, 0, 4);
            //Array.Reverse(lengthBytes);// match the server order
            int length = BitConverter.ToInt32(lengthBytes, 0);

            byte[] jsonBytes = ReadExactly(length); // reading the json

            // if he returned error message and now what we excpected we throw the message
            if (responseCode == CODES.ERROR_RESPONSE)
            {
                string text = _jsonResponseDeserializer.DeserializeResponse<ErrorResponse>(jsonBytes).message;
                System.Windows.MessageBox.Show(text);
                throw new IOException(text);
            }
            return _jsonResponseDeserializer.DeserializeResponse<Tres>(jsonBytes);
        }

        private byte[] ReadExactly(int count)
        {
            byte[] buffer = new byte[count];
            int totalRead = 0;
            while (totalRead < count)
            {
                int bytesRead = _serverStream.Read(buffer, totalRead, count - totalRead); // reading won't read for sure what i ask him to so i will read in a loop until i read all
                if (bytesRead == 0)
                    throw new IOException("connection closed by server!");
                totalRead += bytesRead;
            }
            return buffer;
        }



    }
}
